/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Components/CustomPostFXComponentController.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Asset/AssetSerializer.h>
#include <AzCore/RTTI/BehaviorContext.h>
#include <AzCore/Math/MathUtils.h>

#include <Atom/RPI.Public/Scene.h>

namespace CustomPostFX
{
    void CustomPostFXComponentConfig::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXComponentConfig>()
                ->Version(5)
                ->Field("ShaderAsset", &CustomPostFXComponentConfig::m_shaderAsset)
                ->Field("Properties", &CustomPostFXComponentConfig::m_properties)
                ->Field("Enabled", &CustomPostFXComponentConfig::m_enabled)
                ->Field("Amount", &CustomPostFXComponentConfig::m_amount);

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<CustomPostFXComponentConfig>("Custom PostFX Invert", "Settings for the gem-owned Invert shader")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXComponentConfig::m_shaderAsset, "Shader", "Required compute shader asset")
                    ->DataElement(AZ::Edit::UIHandlers::CheckBox, &CustomPostFXComponentConfig::m_enabled, "Enabled", "Enable the effect")
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXComponentConfig::m_properties, "Properties", "Values exposed by the metadata asset")
                        ->Attribute(AZ::Edit::Attributes::ContainerCanBeModified, false);
            }
        }
    }

    void CustomPostFXComponentController::Reflect(AZ::ReflectContext* context)
    {
        CustomPostFXComponentConfig::Reflect(context);

        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXComponentController>()
                ->Version(0)
                ->Field("Configuration", &CustomPostFXComponentController::m_configuration);

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<CustomPostFXComponentController>(
                    "CustomPostFXComponentController", "")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXComponentController::m_configuration, "Configuration", "")
                        ->Attribute(AZ::Edit::Attributes::Visibility, AZ::Edit::PropertyVisibility::ShowChildrenOnly)
                    ;
            }
        }
    }

    void CustomPostFXComponentController::GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
        AZ_UNUSED(dependent);
    }

    void CustomPostFXComponentController::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("CustomPostFXService"));
    }

    void CustomPostFXComponentController::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("CustomPostFXService"));
    }

    void CustomPostFXComponentController::GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        AZ_UNUSED(required);
    }

    CustomPostFXComponentController::CustomPostFXComponentController(const CustomPostFXComponentConfig& config)
        : m_configuration(config)
    {
    }

    void CustomPostFXComponentController::Activate(AZ::EntityId entityId)
    {
        m_entityId = entityId;
        m_featureProcessor = AZ::RPI::Scene::GetFeatureProcessorForEntity<CustomPostFXFeatureProcessorInterface>(entityId);
        if (!m_featureProcessor)
        {
            AZ_Error("CustomPostFX", false, "CustomPostFXFeatureProcessor is not available in the active scene.");
            return;
        }

        ApplyConfiguration();
    }

    void CustomPostFXComponentController::Deactivate()
    {
        if (m_featureProcessor)
        {
            m_featureProcessor->RemoveInvertSettings(m_entityId);
        }

        m_featureProcessor = nullptr;
        m_entityId.SetInvalid();
    }

    void CustomPostFXComponentController::SetConfiguration(const CustomPostFXComponentConfig& config)
    {
        m_configuration = config;
        ApplyConfiguration();
    }

    const CustomPostFXComponentConfig& CustomPostFXComponentController::GetConfiguration() const
    {
        return m_configuration;
    }

    void CustomPostFXComponentController::ApplyConfiguration()
    {
        if (!m_featureProcessor)
        {
            return;
        }

        m_featureProcessor->SetInvertSettings(
            m_entityId,
            m_configuration.m_shaderAsset.GetId(),
            m_configuration.m_enabled,
            m_configuration.m_properties);
    }
}
