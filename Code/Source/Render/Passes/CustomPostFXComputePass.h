#pragma once

#include <Atom/RPI.Public/Pass/ComputePass.h>
#include <AzCore/std/smart_ptr/shared_ptr.h>

namespace AZ::RPI
{
    struct ComputePassData;
    class ShaderAsset;
}

namespace CustomPostFX
{
    class CustomPostFXComputePass final
        : public AZ::RPI::ComputePass
    {
        AZ_RPI_PASS(CustomPostFXComputePass);

    public:
        enum class ShaderAssetStatus
        {
            Ready,
            Loading,
            Incompatible
        };

        AZ_RTTI(CustomPostFXComputePass, "{58F89AC0-6296-40DA-B412-73AD80DC54BD}", AZ::RPI::ComputePass);
        AZ_CLASS_ALLOCATOR(CustomPostFXComputePass, AZ::SystemAllocator);

        static AZ::RPI::Ptr<CustomPostFXComputePass> Create(const AZ::RPI::PassDescriptor& descriptor);

        ShaderAssetStatus SetShaderAsset(const AZ::Data::AssetId& shaderAssetId);

    private:
        explicit CustomPostFXComputePass(const AZ::RPI::PassDescriptor& descriptor);
        void BuildInternal() override;

        AZStd::shared_ptr<AZ::RPI::ComputePassData> m_computePassData;
        AZ::Data::AssetId m_shaderAssetId;
        AZ::Data::AssetId m_rejectedShaderAssetId;
        AZ::Data::Asset<AZ::RPI::ShaderAsset> m_pendingShaderAsset;
    };
}
