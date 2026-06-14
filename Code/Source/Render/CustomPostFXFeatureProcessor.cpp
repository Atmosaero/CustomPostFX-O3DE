/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include "CustomPostFXFeatureProcessor.h"

#include <AzCore/Asset/AssetManager.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Math/MathUtils.h>
#include <Atom/RPI.Public/Image/StreamingImage.h>
#include <Atom/RPI.Public/RPIUtils.h>
#include <Atom/RPI.Public/Pass/ComputePass.h>
#include <Atom/RPI.Public/Pass/PassFilter.h>
#include <Atom/RPI.Public/Pass/PassSystemInterface.h>
#include <Atom/RPI.Public/RenderPipeline.h>
#include <Atom/RPI.Public/Scene.h>
#include <Atom/RPI.Public/Shader/ShaderResourceGroup.h>
#include <Render/Passes/CustomPostFXComputePass.h>

namespace CustomPostFX
{
    void CustomPostFXFeatureProcessor::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext
                ->Class<CustomPostFXFeatureProcessor, FeatureProcessor>()
                ;
        }
    }

    void CustomPostFXFeatureProcessor::Activate()
    {
        m_settingsDirty = true;
        m_passesDirty = true;
        m_elapsedTime = 0.0f;
    }

    void CustomPostFXFeatureProcessor::Deactivate()
    {
        m_settings.clear();
        m_properties.clear();
    }

    void CustomPostFXFeatureProcessor::Simulate([[maybe_unused]] const FeatureProcessor::SimulatePacket& packet)
    {
        if (m_settingsDirty)
        {
            UpdateAggregateSettings();
            m_settingsDirty = false;
            m_passesDirty = true;
        }

        if (m_passesDirty)
        {
            m_passesDirty = !UpdatePasses();
        }

        UpdateSystemShaderInputs();
    }

    void CustomPostFXFeatureProcessor::AddRenderPasses(AZ::RPI::RenderPipeline* renderPipeline)
    {
        AZ::RPI::AddPassRequestToRenderPipeline(
            renderPipeline,
            "Passes/CustomPostFX/InvertPassRequest.azasset",
            "PostProcessPass",
            false);
    }

    void CustomPostFXFeatureProcessor::OnRenderPipelineChanged(
        [[maybe_unused]] AZ::RPI::RenderPipeline* renderPipeline,
        AZ::RPI::SceneNotification::RenderPipelineChangeType changeType)
    {
        if (changeType == AZ::RPI::SceneNotification::RenderPipelineChangeType::Added ||
            changeType == AZ::RPI::SceneNotification::RenderPipelineChangeType::PassChanged)
        {
            m_passesDirty = true;
        }
    }

    void CustomPostFXFeatureProcessor::SetInvertSettings(
        AZ::EntityId entityId,
        const AZ::Data::AssetId& shaderAssetId,
        bool enabled,
        const AZStd::vector<CustomPostFXPropertyValue>& properties)
    {
        m_settings[entityId] = { enabled, shaderAssetId, properties };
        m_settingsDirty = true;
    }

    void CustomPostFXFeatureProcessor::RemoveInvertSettings(AZ::EntityId entityId)
    {
        m_settings.erase(entityId);
        m_settingsDirty = true;
    }

    void CustomPostFXFeatureProcessor::UpdateAggregateSettings()
    {
        m_enabled = false;
        m_shaderAssetId.SetInvalid();
        m_properties.clear();

        for (const auto& settingsEntry : m_settings)
        {
            const InvertSettings& settings = settingsEntry.second;
            if (settings.m_enabled && settings.m_shaderAssetId.IsValid())
            {
                m_enabled = true;
                if (!m_shaderAssetId.IsValid())
                {
                    m_shaderAssetId = settings.m_shaderAssetId;
                    m_properties = settings.m_properties;
                }
            }
        }
    }

    bool CustomPostFXFeatureProcessor::UpdatePasses()
    {
        bool allPassesReady = true;

        for (const AZ::RPI::RenderPipelinePtr& renderPipeline : GetParentScene()->GetRenderPipelines())
        {
            if (CustomPostFXComputePass* invertPass = FindInvertPass(renderPipeline.get()))
            {
                CustomPostFXComputePass::ShaderAssetStatus shaderStatus =
                    CustomPostFXComputePass::ShaderAssetStatus::Ready;
                if (m_enabled)
                {
                    shaderStatus = invertPass->SetShaderAsset(m_shaderAssetId);
                }
                const bool shaderReady = shaderStatus == CustomPostFXComputePass::ShaderAssetStatus::Ready;
                invertPass->SetEnabled(m_enabled && shaderReady);

                if (!shaderReady)
                {
                    allPassesReady &= shaderStatus != CustomPostFXComputePass::ShaderAssetStatus::Loading;
                    continue;
                }

                if (AZ::Data::Instance<AZ::RPI::ShaderResourceGroup> passSrg = invertPass->GetShaderResourceGroup())
                {
                    for (CustomPostFXPropertyValue& property : m_properties)
                    {
                        const AZ::Name inputName(property.m_name);
                        if (property.m_type == CustomPostFXPropertyType::Texture2D)
                        {
                            const AZ::RHI::ShaderInputImageIndex imageIndex = passSrg->FindShaderInputImageIndex(inputName);
                            if (imageIndex.IsNull() || !property.m_textureValue.GetId().IsValid())
                            {
                                continue;
                            }

                            if (!property.m_textureValue.IsReady())
                            {
                                property.m_textureValue = AZ::Data::AssetManager::Instance().GetAsset<AZ::RPI::StreamingImageAsset>(
                                    property.m_textureValue.GetId(), AZ::Data::AssetLoadBehavior::PreLoad);
                                allPassesReady = false;
                                continue;
                            }

                            passSrg->SetImage(imageIndex, AZ::RPI::StreamingImage::FindOrCreate(property.m_textureValue));
                            continue;
                        }

                        const AZ::RHI::ShaderInputConstantIndex constantIndex = passSrg->FindShaderInputConstantIndex(inputName);
                        if (constantIndex.IsNull())
                        {
                            continue;
                        }

                        switch (property.m_type)
                        {
                        case CustomPostFXPropertyType::Float:
                            passSrg->SetConstant(constantIndex, property.m_value);
                            break;
                        case CustomPostFXPropertyType::Bool:
                            passSrg->SetConstant(constantIndex, property.m_boolValue);
                            break;
                        case CustomPostFXPropertyType::Vector2:
                            passSrg->SetConstant(constantIndex, property.m_vector2Value);
                            break;
                        case CustomPostFXPropertyType::Vector3:
                            passSrg->SetConstant(constantIndex, property.m_vector3Value);
                            break;
                        case CustomPostFXPropertyType::Vector4:
                            passSrg->SetConstant(constantIndex, property.m_vector4Value);
                            break;
                        case CustomPostFXPropertyType::Color:
                            passSrg->SetConstant(constantIndex, property.m_colorValue);
                            break;
                        case CustomPostFXPropertyType::Texture2D:
                            break;
                        }
                    }
                }
                else
                {
                    allPassesReady = false;
                }
            }
        }

        return allPassesReady;
    }

    void CustomPostFXFeatureProcessor::UpdateSystemShaderInputs()
    {
        if (!m_enabled)
        {
            return;
        }

        float deltaTime = 0.0f;
        AZ::TickRequestBus::BroadcastResult(deltaTime, &AZ::TickRequests::GetTickDeltaTime);
        m_elapsedTime += deltaTime;

        for (const AZ::RPI::RenderPipelinePtr& renderPipeline : GetParentScene()->GetRenderPipelines())
        {
            CustomPostFXComputePass* customPostFXPass = FindInvertPass(renderPipeline.get());
            if (!customPostFXPass || !customPostFXPass->IsEnabled())
            {
                continue;
            }

            if (AZ::Data::Instance<AZ::RPI::ShaderResourceGroup> passSrg = customPostFXPass->GetShaderResourceGroup())
            {
                const AZ::RHI::ShaderInputConstantIndex timeIndex =
                    passSrg->FindShaderInputConstantIndex(AZ::Name("m_time"));
                if (!timeIndex.IsNull())
                {
                    passSrg->SetConstant(timeIndex, m_elapsedTime);
                }
            }
        }
    }

    CustomPostFXComputePass* CustomPostFXFeatureProcessor::FindInvertPass(AZ::RPI::RenderPipeline* renderPipeline) const
    {
        const AZ::RPI::PassFilter filter = AZ::RPI::PassFilter::CreateWithPassName(AZ::Name("CustomPostFXInvertPass"), renderPipeline);
        return azrtti_cast<CustomPostFXComputePass*>(AZ::RPI::PassSystemInterface::Get()->FindFirstPass(filter));
    }
}
