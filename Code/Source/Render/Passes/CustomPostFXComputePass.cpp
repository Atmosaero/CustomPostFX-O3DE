#include <Render/Passes/CustomPostFXComputePass.h>

#include <AzCore/Asset/AssetManager.h>
#include <Atom/RHI.Reflect/ShaderResourceGroupLayout.h>
#include <Atom/RPI.Reflect/Pass/ComputePassData.h>
#include <Atom/RPI.Reflect/Pass/PassRequest.h>
#include <Atom/RPI.Reflect/Pass/PassTemplate.h>
#include <Atom/RPI.Reflect/Shader/ShaderAsset.h>

namespace CustomPostFX
{
    AZ::RPI::Ptr<CustomPostFXComputePass> CustomPostFXComputePass::Create(const AZ::RPI::PassDescriptor& descriptor)
    {
        return aznew CustomPostFXComputePass(descriptor);
    }

    CustomPostFXComputePass::CustomPostFXComputePass(const AZ::RPI::PassDescriptor& descriptor)
        : AZ::RPI::ComputePass(descriptor)
    {
        const AZ::RPI::PassData* passData = descriptor.m_passData.get();
        if (!passData && descriptor.m_passRequest)
        {
            passData = descriptor.m_passRequest->m_passData.get();
        }
        if (!passData && descriptor.m_passTemplate)
        {
            passData = descriptor.m_passTemplate->m_passData.get();
        }

        if (const auto* computePassData = azrtti_cast<const AZ::RPI::ComputePassData*>(passData))
        {
            m_computePassData = AZStd::make_shared<AZ::RPI::ComputePassData>(*computePassData);
            m_shaderAssetId = m_computePassData->m_shaderReference.m_assetId;
        }
    }

    void CustomPostFXComputePass::BuildInternal()
    {
        AZ::RPI::ComputePass::BuildInternal();

        AZ::RPI::PassAttachmentBinding* depthBinding = FindAttachmentBinding(AZ::Name("DepthLinear"));
        if (!depthBinding || !m_shaderResourceGroup)
        {
            return;
        }

        const AZ::RHI::ShaderInputImageIndex depthIndex =
            m_shaderResourceGroup->GetLayout()->FindShaderInputImageIndex(AZ::Name("m_depthTexture"));
        depthBinding->m_shaderInputIndex = depthIndex.IsNull()
            ? AZ::RPI::PassAttachmentBinding::ShaderInputNoBind
            : aznumeric_cast<int16_t>(depthIndex.GetIndex());
    }

    CustomPostFXComputePass::ShaderAssetStatus CustomPostFXComputePass::SetShaderAsset(
        const AZ::Data::AssetId& shaderAssetId)
    {
        if (!shaderAssetId.IsValid())
        {
            return ShaderAssetStatus::Incompatible;
        }

        if (shaderAssetId == m_shaderAssetId)
        {
            return ShaderAssetStatus::Ready;
        }

        if (shaderAssetId == m_rejectedShaderAssetId)
        {
            return ShaderAssetStatus::Incompatible;
        }

        if (!m_computePassData)
        {
            AZ_Error("CustomPostFX", false, "CustomPostFXComputePass could not retain its ComputePassData.");
            return ShaderAssetStatus::Incompatible;
        }

        if (m_pendingShaderAsset.GetId() != shaderAssetId)
        {
            m_pendingShaderAsset = AZ::Data::AssetManager::Instance().GetAsset<AZ::RPI::ShaderAsset>(
                shaderAssetId, AZ::Data::AssetLoadBehavior::PreLoad);
        }

        if (!m_pendingShaderAsset.IsReady())
        {
            if (!m_pendingShaderAsset.IsError())
            {
                return ShaderAssetStatus::Loading;
            }

            m_rejectedShaderAssetId = shaderAssetId;
            AZ_Error("CustomPostFX", false, "The selected CustomPostFX shader asset could not be loaded.");
            return ShaderAssetStatus::Incompatible;
        }

        const AZ::RHI::Ptr<AZ::RHI::ShaderResourceGroupLayout> passSrgLayout =
            m_pendingShaderAsset->FindShaderResourceGroupLayout(AZ::Name("PassSrg"));
        const bool hasRequiredInputs = passSrgLayout &&
            !passSrgLayout->FindShaderInputImageIndex(AZ::Name("m_inputOutput")).IsNull() &&
            !passSrgLayout->FindShaderInputConstantIndex(AZ::Name("m_amount")).IsNull();

        if (!hasRequiredInputs)
        {
            m_rejectedShaderAssetId = shaderAssetId;
            AZ_Error(
                "CustomPostFX",
                false,
                "The selected shader is not compatible with CustomPostFX. It must define PassSrg with "
                "RWTexture2D m_inputOutput and float m_amount.");
            return ShaderAssetStatus::Incompatible;
        }

        m_rejectedShaderAssetId.SetInvalid();
        m_computePassData->m_shaderReference.m_assetId = shaderAssetId;
        m_computePassData->m_shaderReference.m_filePath.clear();
        if (m_passDescriptor.m_passRequest)
        {
            m_passDescriptor.m_passRequest->m_passData = m_computePassData;
        }
        else
        {
            m_passDescriptor.m_passData = m_computePassData;
        }
        m_shaderAssetId = shaderAssetId;
        LoadShader();
        QueueForBuildAndInitialization();
        m_pendingShaderAsset = {};
        return ShaderAssetStatus::Ready;
    }
}
