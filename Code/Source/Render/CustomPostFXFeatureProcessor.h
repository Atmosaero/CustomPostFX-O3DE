/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <CustomPostFX/CustomPostFXFeatureProcessorInterface.h>
#include <AzCore/std/containers/unordered_map.h>

namespace AZ::RPI
{
    class ComputePass;
    class RenderPipeline;
}

namespace CustomPostFX
{
    class CustomPostFXComputePass;
}

namespace CustomPostFX
{
    class CustomPostFXFeatureProcessor final
        : public CustomPostFXFeatureProcessorInterface
    {
    public:
        AZ_RTTI(CustomPostFXFeatureProcessor, "{3A90D0FE-9720-4ED5-8754-C9410AA127B3}", CustomPostFXFeatureProcessorInterface);
        AZ_CLASS_ALLOCATOR(CustomPostFXFeatureProcessor, AZ::SystemAllocator)

        static void Reflect(AZ::ReflectContext* context);

        CustomPostFXFeatureProcessor() = default;
        virtual ~CustomPostFXFeatureProcessor() = default;

        // FeatureProcessor overrides
        void Activate() override;
        void Deactivate() override;
        void Simulate(const FeatureProcessor::SimulatePacket& packet) override;
        void AddRenderPasses(AZ::RPI::RenderPipeline* renderPipeline) override;
        void OnRenderPipelineChanged(
            AZ::RPI::RenderPipeline* renderPipeline,
            AZ::RPI::SceneNotification::RenderPipelineChangeType changeType) override;

        void SetInvertSettings(
            AZ::EntityId entityId,
            const AZ::Data::AssetId& shaderAssetId,
            bool enabled,
            const AZStd::vector<CustomPostFXPropertyValue>& properties) override;
        void RemoveInvertSettings(AZ::EntityId entityId) override;

    private:
        struct InvertSettings
        {
            bool m_enabled = false;
            AZ::Data::AssetId m_shaderAssetId;
            AZStd::vector<CustomPostFXPropertyValue> m_properties;
        };

        void UpdateAggregateSettings();
        bool UpdatePasses();
        void UpdateSystemShaderInputs();
        CustomPostFXComputePass* FindInvertPass(AZ::RPI::RenderPipeline* renderPipeline) const;

        AZStd::unordered_map<AZ::EntityId, InvertSettings> m_settings;
        bool m_enabled = false;
        bool m_settingsDirty = true;
        bool m_passesDirty = true;
        float m_elapsedTime = 0.0f;
        AZ::Data::AssetId m_shaderAssetId;
        AZStd::vector<CustomPostFXPropertyValue> m_properties;
    };
}
