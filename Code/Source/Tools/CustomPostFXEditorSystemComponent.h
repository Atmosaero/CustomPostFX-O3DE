/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzToolsFramework/API/ToolsApplicationAPI.h>
#include <AzToolsFramework/AssetBrowser/AssetBrowserBus.h>

#include <Clients/CustomPostFXSystemComponent.h>

namespace CustomPostFX
{
    /// System component for CustomPostFX editor
    class CustomPostFXEditorSystemComponent
        : public CustomPostFXSystemComponent
        , protected AzToolsFramework::EditorEvents::Bus::Handler
        , private AzToolsFramework::AssetBrowser::AssetBrowserInteractionNotificationBus::Handler
    {
        using BaseSystemComponent = CustomPostFXSystemComponent;
    public:
        AZ_COMPONENT_DECL(CustomPostFXEditorSystemComponent);

        static void Reflect(AZ::ReflectContext* context);

        CustomPostFXEditorSystemComponent();
        ~CustomPostFXEditorSystemComponent();

    private:
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
        static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

        // AZ::Component
        void Activate() override;
        void Deactivate() override;

        // AzToolsFramework::AssetBrowser::AssetBrowserInteractionNotificationBus
        void AddSourceFileCreators(
            const char* fullSourceFolderName,
            const AZ::Uuid& sourceUUID,
            AzToolsFramework::AssetBrowser::SourceFileCreatorList& creators) override;

        AZ::Outcome<void, AZStd::string> CreateEffectFiles(AZStd::string_view sourceFilepath) const;
        AZ::Outcome<void, AZStd::string> SaveTextFile(AZStd::string_view fullFilepath, AZStd::string_view contents) const;

        static constexpr char ShaderExtension[] = ".shader";
        static constexpr char AzslExtension[] = ".azsl";
        static constexpr char MetadataExtension[] = ".custompostfx.json";
        static constexpr char DefaultEffectName[] = "NewCustomPostFX";
    };
} // namespace CustomPostFX
