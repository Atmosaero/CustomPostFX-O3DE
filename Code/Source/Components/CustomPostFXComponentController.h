/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Component/Component.h>
#include <Atom/RPI.Reflect/Shader/ShaderAsset.h>
#include <CustomPostFX/CustomPostFXEffectMetadata.h>
#include <CustomPostFX/CustomPostFXFeatureProcessorInterface.h>

namespace CustomPostFX
{
    class CustomPostFXComponentConfig final
        : public AZ::ComponentConfig
    {
    public:
        AZ_RTTI(CustomPostFXComponentConfig, "{FEA59A88-14C9-4AF9-8F31-855A85D694E5}", ComponentConfig);
        AZ_CLASS_ALLOCATOR(CustomPostFXComponentConfig, AZ::SystemAllocator);
        static void Reflect(AZ::ReflectContext* context);

        CustomPostFXComponentConfig() = default;

        AZ::Data::Asset<AZ::RPI::ShaderAsset> m_shaderAsset;
        AZStd::vector<CustomPostFXPropertyValue> m_properties;
        bool m_enabled = true;
        float m_amount = 1.0f;
    };

    class CustomPostFXComponentController final
    {
    public:
        friend class EditorCustomPostFXComponent;

        AZ_RTTI(CustomPostFXComponentController, "{1A2BA734-A528-47B5-ADD0-7B50BF5AC65B}");
        AZ_CLASS_ALLOCATOR(CustomPostFXComponentController, AZ::SystemAllocator);

        static void Reflect(AZ::ReflectContext* context);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        CustomPostFXComponentController() = default;
        CustomPostFXComponentController(const CustomPostFXComponentConfig& config);

        void Activate(AZ::EntityId entityId);
        void Deactivate();
        void SetConfiguration(const CustomPostFXComponentConfig& config);
        const CustomPostFXComponentConfig& GetConfiguration() const;

    private:
        AZ_DISABLE_COPY(CustomPostFXComponentController);

        void ApplyConfiguration();

        CustomPostFXFeatureProcessorInterface* m_featureProcessor = nullptr;
        AZ::EntityId m_entityId;
        CustomPostFXComponentConfig m_configuration;
    };
}
