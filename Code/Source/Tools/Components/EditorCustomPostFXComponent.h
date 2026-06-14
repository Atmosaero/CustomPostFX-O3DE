/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Atom/Feature/Utils/EditorRenderComponentAdapter.h>

#include <Components/CustomPostFXComponent.h>

#include <CustomPostFX/CustomPostFXTypeIds.h>

namespace CustomPostFX
{
    inline constexpr AZ::TypeId EditorComponentTypeId { "{6DDC8D63-477E-4524-BED6-9283354652D3}" };

    class EditorCustomPostFXComponent final
        : public AZ::Render::EditorRenderComponentAdapter<CustomPostFXComponentController, CustomPostFXComponent, CustomPostFXComponentConfig>
    {
    public:
        using BaseClass = AZ::Render::EditorRenderComponentAdapter <CustomPostFXComponentController, CustomPostFXComponent, CustomPostFXComponentConfig>;
        AZ_EDITOR_COMPONENT(EditorCustomPostFXComponent, EditorComponentTypeId, BaseClass);

        static void Reflect(AZ::ReflectContext* context);

        EditorCustomPostFXComponent();
        EditorCustomPostFXComponent(const CustomPostFXComponentConfig& config);

        void Activate() override;

    protected:
        AZ::u32 OnConfigurationChanged() override;

    private:
        bool SynchronizePropertiesFromMetadata();

        AZ::Data::AssetId m_lastShaderAssetId;

    };
}
