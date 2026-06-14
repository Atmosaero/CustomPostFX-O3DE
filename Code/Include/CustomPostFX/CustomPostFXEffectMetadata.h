#pragma once

#include <AzCore/RTTI/ReflectContext.h>
#include <AzCore/Math/Color.h>
#include <AzCore/Math/Vector2.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Math/Vector4.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/std/containers/vector.h>
#include <AzCore/std/string/string.h>
#include <Atom/RPI.Reflect/Image/StreamingImageAsset.h>

namespace CustomPostFX
{
    enum class CustomPostFXPropertyType : AZ::u8
    {
        Float,
        Bool,
        Vector2,
        Vector3,
        Vector4,
        Color,
        Texture2D
    };

    struct CustomPostFXPropertyDefinition
    {
        AZ_TYPE_INFO(CustomPostFXPropertyDefinition, "{4FEA6673-03AD-4310-930E-F7CE405CB62E}");
        AZ_CLASS_ALLOCATOR(CustomPostFXPropertyDefinition, AZ::SystemAllocator);

        static void Reflect(AZ::ReflectContext* context);

        AZStd::string m_name;
        AZStd::string m_displayName;
        AZStd::string m_type = "Float";
        float m_defaultValue = 0.0f;
        bool m_defaultBool = false;
        AZStd::vector<float> m_defaultVector;
        float m_min = 0.0f;
        float m_max = 1.0f;
    };

    struct CustomPostFXEffectMetadata
    {
        AZ_TYPE_INFO(CustomPostFXEffectMetadata, "{EA82FDF2-652E-4AD3-B59B-CB38F6F66715}");
        AZ_CLASS_ALLOCATOR(CustomPostFXEffectMetadata, AZ::SystemAllocator);

        static void Reflect(AZ::ReflectContext* context);

        AZStd::vector<CustomPostFXPropertyDefinition> m_properties;
    };

    struct CustomPostFXPropertyValue
    {
        AZ_TYPE_INFO(CustomPostFXPropertyValue, "{C40444B2-A0EE-43FC-B8D7-D9707444CA17}");
        AZ_CLASS_ALLOCATOR(CustomPostFXPropertyValue, AZ::SystemAllocator);

        static void Reflect(AZ::ReflectContext* context);

        AZ::u32 GetFloatVisibility() const;
        AZ::u32 GetBoolVisibility() const;
        AZ::u32 GetVector2Visibility() const;
        AZ::u32 GetVector3Visibility() const;
        AZ::u32 GetVector4Visibility() const;
        AZ::u32 GetColorVisibility() const;
        AZ::u32 GetTextureVisibility() const;

        AZStd::string m_name;
        AZStd::string m_displayName;
        CustomPostFXPropertyType m_type = CustomPostFXPropertyType::Float;
        float m_value = 0.0f;
        bool m_boolValue = false;
        AZ::Vector2 m_vector2Value = AZ::Vector2::CreateZero();
        AZ::Vector3 m_vector3Value = AZ::Vector3::CreateZero();
        AZ::Vector4 m_vector4Value = AZ::Vector4::CreateZero();
        AZ::Color m_colorValue = AZ::Color::CreateOne();
        AZ::Data::Asset<AZ::RPI::StreamingImageAsset> m_textureValue;
        float m_min = 0.0f;
        float m_max = 1.0f;
    };
}

AZ_TYPE_INFO_SPECIALIZE(CustomPostFX::CustomPostFXPropertyType, "{73222514-FE3D-4E45-9CB7-10CC64B21925}");
