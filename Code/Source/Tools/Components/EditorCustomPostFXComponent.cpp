/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <Tools/Components/EditorCustomPostFXComponent.h>

#include <Atom/RPI.Edit/Common/JsonUtils.h>
#include <AzCore/IO/FileIO.h>
#include <AzCore/Math/MathUtils.h>
#include <AzCore/std/containers/unordered_map.h>
#include <AzToolsFramework/API/EditorAssetSystemAPI.h>

namespace CustomPostFX
{
    namespace
    {
        CustomPostFXPropertyType ParsePropertyType(const AZStd::string& type)
        {
            if (type == "Bool") return CustomPostFXPropertyType::Bool;
            if (type == "Vector2") return CustomPostFXPropertyType::Vector2;
            if (type == "Vector3") return CustomPostFXPropertyType::Vector3;
            if (type == "Vector4") return CustomPostFXPropertyType::Vector4;
            if (type == "Color") return CustomPostFXPropertyType::Color;
            if (type == "Texture2D") return CustomPostFXPropertyType::Texture2D;
            return CustomPostFXPropertyType::Float;
        }

        float GetVectorDefault(const AZStd::vector<float>& values, size_t index, float fallback)
        {
            return index < values.size() ? values[index] : fallback;
        }
    }

    void EditorCustomPostFXComponent::Reflect(AZ::ReflectContext* context)
    {
        BaseClass::Reflect(context);

        if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<EditorCustomPostFXComponent, BaseClass>()
                ;

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<EditorCustomPostFXComponent>(
                    "Custom PostFX", "The Custom PostFX component")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::Category, "Graphics")
                        ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg")
                        ->Attribute(AZ::Edit::Attributes::ViewportIcon, "Icons/Components/Viewport/Component_Placeholder.svg")
                        ->Attribute(AZ::Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                        ->Attribute(AZ::Edit::Attributes::HelpPageURL, "")
                    ;
            }
        }

        if (auto behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
        {
            behaviorContext->ConstantProperty(CustomPostFXEditorSystemComponentTypeId, BehaviorConstant(AZ::Uuid(CustomPostFXEditorSystemComponentTypeId)))
                ->Attribute(AZ::Script::Attributes::Module, "render")
                ->Attribute(AZ::Script::Attributes::Scope, AZ::Script::Attributes::ScopeFlags::Automation);
        }
    }

    EditorCustomPostFXComponent::EditorCustomPostFXComponent()
    {
    }

    EditorCustomPostFXComponent::EditorCustomPostFXComponent(const CustomPostFXComponentConfig& config)
        : BaseClass(config)
    {
    }

    void EditorCustomPostFXComponent::Activate()
    {
        m_lastShaderAssetId.SetInvalid();
        SynchronizePropertiesFromMetadata();
        BaseClass::Activate();
    }

    AZ::u32 EditorCustomPostFXComponent::OnConfigurationChanged()
    {
        const bool propertiesChanged = SynchronizePropertiesFromMetadata();
        BaseClass::OnConfigurationChanged();
        return propertiesChanged ? AZ::Edit::PropertyRefreshLevels::EntireTree : AZ::Edit::PropertyRefreshLevels::None;
    }

    bool EditorCustomPostFXComponent::SynchronizePropertiesFromMetadata()
    {
        CustomPostFXComponentConfig& configuration = m_controller.m_configuration;
        const AZ::Data::AssetId shaderAssetId = configuration.m_shaderAsset.GetId();
        if (shaderAssetId == m_lastShaderAssetId)
        {
            return false;
        }

        m_lastShaderAssetId = shaderAssetId;
        if (!shaderAssetId.IsValid())
        {
            configuration.m_properties.clear();
            return true;
        }

        AZStd::string shaderSourcePath;
        const AZStd::string shaderProductPath = configuration.m_shaderAsset.GetHint();
        bool sourcePathResolved = false;
        AzToolsFramework::AssetSystemRequestBus::BroadcastResult(
            sourcePathResolved,
            &AzToolsFramework::AssetSystemRequestBus::Events::GetFullSourcePathFromRelativeProductPath,
            shaderProductPath,
            shaderSourcePath);

        if (!sourcePathResolved)
        {
            configuration.m_properties.clear();
            return true;
        }

        AZStd::string metadataPath = shaderSourcePath;
        const size_t extensionPosition = metadataPath.find_last_of('.');
        if (extensionPosition != AZStd::string::npos)
        {
            metadataPath.erase(extensionPosition);
        }
        metadataPath += ".custompostfx.json";

        if (!AZ::IO::FileIOBase::GetInstance()->Exists(metadataPath.c_str()))
        {
            configuration.m_properties.clear();
            return true;
        }

        CustomPostFXEffectMetadata metadata;
        if (!AZ::RPI::JsonUtils::LoadObjectFromFile(metadataPath, metadata))
        {
            return false;
        }

        AZStd::unordered_map<AZStd::string, CustomPostFXPropertyValue> existingValues;
        for (const CustomPostFXPropertyValue& property : configuration.m_properties)
        {
            existingValues[property.m_name] = property;
        }

        AZStd::vector<CustomPostFXPropertyValue> synchronizedProperties;
        synchronizedProperties.reserve(metadata.m_properties.size());
        for (const CustomPostFXPropertyDefinition& definition : metadata.m_properties)
        {
            if (definition.m_name.empty())
            {
                continue;
            }

            const float minValue = AZStd::min(definition.m_min, definition.m_max);
            const float maxValue = AZStd::max(definition.m_min, definition.m_max);
            const auto existingValue = existingValues.find(definition.m_name);
            const CustomPostFXPropertyType propertyType = ParsePropertyType(definition.m_type);
            const bool preserveExistingValue = existingValue != existingValues.end() && existingValue->second.m_type == propertyType;

            CustomPostFXPropertyValue property;
            property.m_name = definition.m_name;
            property.m_displayName = definition.m_displayName.empty() ? definition.m_name : definition.m_displayName;
            property.m_type = propertyType;
            property.m_min = minValue;
            property.m_max = maxValue;
            property.m_value = AZ::GetClamp(
                preserveExistingValue ? existingValue->second.m_value : definition.m_defaultValue,
                minValue,
                maxValue);
            property.m_boolValue = preserveExistingValue ? existingValue->second.m_boolValue : definition.m_defaultBool;
            property.m_vector2Value = preserveExistingValue
                ? existingValue->second.m_vector2Value
                : AZ::Vector2(GetVectorDefault(definition.m_defaultVector, 0, 0.0f), GetVectorDefault(definition.m_defaultVector, 1, 0.0f));
            property.m_vector3Value = preserveExistingValue
                ? existingValue->second.m_vector3Value
                : AZ::Vector3(
                    GetVectorDefault(definition.m_defaultVector, 0, 0.0f),
                    GetVectorDefault(definition.m_defaultVector, 1, 0.0f),
                    GetVectorDefault(definition.m_defaultVector, 2, 0.0f));
            property.m_vector4Value = preserveExistingValue
                ? existingValue->second.m_vector4Value
                : AZ::Vector4(
                    GetVectorDefault(definition.m_defaultVector, 0, 0.0f),
                    GetVectorDefault(definition.m_defaultVector, 1, 0.0f),
                    GetVectorDefault(definition.m_defaultVector, 2, 0.0f),
                    GetVectorDefault(definition.m_defaultVector, 3, 0.0f));
            property.m_colorValue = preserveExistingValue
                ? existingValue->second.m_colorValue
                : AZ::Color(
                    GetVectorDefault(definition.m_defaultVector, 0, 1.0f),
                    GetVectorDefault(definition.m_defaultVector, 1, 1.0f),
                    GetVectorDefault(definition.m_defaultVector, 2, 1.0f),
                    GetVectorDefault(definition.m_defaultVector, 3, 1.0f));
            if (preserveExistingValue)
            {
                property.m_textureValue = existingValue->second.m_textureValue;
            }
            synchronizedProperties.push_back(AZStd::move(property));
        }

        configuration.m_properties = AZStd::move(synchronizedProperties);
        return true;
    }

}
