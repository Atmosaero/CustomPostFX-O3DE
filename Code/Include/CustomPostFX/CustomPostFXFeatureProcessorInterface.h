/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Component/EntityId.h>
#include <AzCore/Asset/AssetCommon.h>
#include <Atom/RPI.Public/FeatureProcessor.h>
#include <CustomPostFX/CustomPostFXEffectMetadata.h>

namespace CustomPostFX
{
    class CustomPostFXFeatureProcessorInterface
        : public AZ::RPI::FeatureProcessor
    {
    public:
        AZ_RTTI(CustomPostFXFeatureProcessorInterface, "{BFB3F4DB-1BC7-4640-8E52-A9C20AC59237}", AZ::RPI::FeatureProcessor);

        virtual void SetInvertSettings(
            AZ::EntityId entityId,
            const AZ::Data::AssetId& shaderAssetId,
            bool enabled,
            const AZStd::vector<CustomPostFXPropertyValue>& properties) = 0;
        virtual void RemoveInvertSettings(AZ::EntityId entityId) = 0;
    };
}
