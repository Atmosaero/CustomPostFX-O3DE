/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Components/CustomPostFXComponentController.h>
#include <AzFramework/Components/ComponentAdapter.h>

namespace CustomPostFX
{
    inline constexpr AZ::TypeId CustomPostFXComponentTypeId { "{4C5C72DD-C19B-4ECE-B8EA-67380A4EB901}" };

    class CustomPostFXComponent final
        : public AzFramework::Components::ComponentAdapter<CustomPostFXComponentController, CustomPostFXComponentConfig>
    {
    public:
        using BaseClass = AzFramework::Components::ComponentAdapter<CustomPostFXComponentController, CustomPostFXComponentConfig>;
        AZ_COMPONENT(CustomPostFXComponent, CustomPostFXComponentTypeId, BaseClass);

        CustomPostFXComponent() = default;
        CustomPostFXComponent(const CustomPostFXComponentConfig& config);

        static void Reflect(AZ::ReflectContext* context);
    };
}
