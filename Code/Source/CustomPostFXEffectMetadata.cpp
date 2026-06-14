#include <CustomPostFX/CustomPostFXEffectMetadata.h>

#include <AzCore/Serialization/EditContext.h>
#include <AzCore/Serialization/SerializeContext.h>

namespace CustomPostFX
{
    void CustomPostFXPropertyDefinition::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXPropertyDefinition>()
                ->Version(0)
                ->Field("Name", &CustomPostFXPropertyDefinition::m_name)
                ->Field("DisplayName", &CustomPostFXPropertyDefinition::m_displayName)
                ->Field("Type", &CustomPostFXPropertyDefinition::m_type)
                ->Field("Default", &CustomPostFXPropertyDefinition::m_defaultValue)
                ->Field("DefaultBool", &CustomPostFXPropertyDefinition::m_defaultBool)
                ->Field("DefaultVector", &CustomPostFXPropertyDefinition::m_defaultVector)
                ->Field("Min", &CustomPostFXPropertyDefinition::m_min)
                ->Field("Max", &CustomPostFXPropertyDefinition::m_max);
        }
    }

    void CustomPostFXEffectMetadata::Reflect(AZ::ReflectContext* context)
    {
        CustomPostFXPropertyDefinition::Reflect(context);

        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXEffectMetadata>()
                ->Version(0)
                ->Field("Properties", &CustomPostFXEffectMetadata::m_properties);
        }
    }

    void CustomPostFXPropertyValue::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Enum<CustomPostFXPropertyType>()
                ->Value("Float", CustomPostFXPropertyType::Float)
                ->Value("Bool", CustomPostFXPropertyType::Bool)
                ->Value("Vector2", CustomPostFXPropertyType::Vector2)
                ->Value("Vector3", CustomPostFXPropertyType::Vector3)
                ->Value("Vector4", CustomPostFXPropertyType::Vector4)
                ->Value("Color", CustomPostFXPropertyType::Color)
                ->Value("Texture2D", CustomPostFXPropertyType::Texture2D);

            serializeContext->Class<CustomPostFXPropertyValue>()
                ->Version(1)
                ->Field("Name", &CustomPostFXPropertyValue::m_name)
                ->Field("DisplayName", &CustomPostFXPropertyValue::m_displayName)
                ->Field("Type", &CustomPostFXPropertyValue::m_type)
                ->Field("Value", &CustomPostFXPropertyValue::m_value)
                ->Field("BoolValue", &CustomPostFXPropertyValue::m_boolValue)
                ->Field("Vector2Value", &CustomPostFXPropertyValue::m_vector2Value)
                ->Field("Vector3Value", &CustomPostFXPropertyValue::m_vector3Value)
                ->Field("Vector4Value", &CustomPostFXPropertyValue::m_vector4Value)
                ->Field("ColorValue", &CustomPostFXPropertyValue::m_colorValue)
                ->Field("TextureValue", &CustomPostFXPropertyValue::m_textureValue)
                ->Field("Min", &CustomPostFXPropertyValue::m_min)
                ->Field("Max", &CustomPostFXPropertyValue::m_max);

            if (AZ::EditContext* editContext = serializeContext->GetEditContext())
            {
                editContext->Class<CustomPostFXPropertyValue>("Shader Property", "Custom post-process shader property")
                    ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                    ->DataElement(AZ::Edit::UIHandlers::Slider, &CustomPostFXPropertyValue::m_value, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetFloatVisibility)
                        ->Attribute(AZ::Edit::Attributes::Min, &CustomPostFXPropertyValue::m_min)
                        ->Attribute(AZ::Edit::Attributes::Max, &CustomPostFXPropertyValue::m_max)
                    ->DataElement(AZ::Edit::UIHandlers::CheckBox, &CustomPostFXPropertyValue::m_boolValue, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetBoolVisibility)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXPropertyValue::m_vector2Value, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetVector2Visibility)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXPropertyValue::m_vector3Value, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetVector3Visibility)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXPropertyValue::m_vector4Value, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetVector4Visibility)
                    ->DataElement(AZ::Edit::UIHandlers::Color, &CustomPostFXPropertyValue::m_colorValue, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetColorVisibility)
                    ->DataElement(AZ::Edit::UIHandlers::Default, &CustomPostFXPropertyValue::m_textureValue, "Value", "")
                        ->Attribute(AZ::Edit::Attributes::NameLabelOverride, &CustomPostFXPropertyValue::m_displayName)
                        ->Attribute(AZ::Edit::Attributes::Visibility, &CustomPostFXPropertyValue::GetTextureVisibility);
            }
        }
    }

    AZ::u32 CustomPostFXPropertyValue::GetFloatVisibility() const { return m_type == CustomPostFXPropertyType::Float ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetBoolVisibility() const { return m_type == CustomPostFXPropertyType::Bool ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetVector2Visibility() const { return m_type == CustomPostFXPropertyType::Vector2 ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetVector3Visibility() const { return m_type == CustomPostFXPropertyType::Vector3 ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetVector4Visibility() const { return m_type == CustomPostFXPropertyType::Vector4 ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetColorVisibility() const { return m_type == CustomPostFXPropertyType::Color ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
    AZ::u32 CustomPostFXPropertyValue::GetTextureVisibility() const { return m_type == CustomPostFXPropertyType::Texture2D ? AZ::Edit::PropertyVisibility::Show : AZ::Edit::PropertyVisibility::Hide; }
}
