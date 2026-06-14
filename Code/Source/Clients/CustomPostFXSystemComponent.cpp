/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include "CustomPostFXSystemComponent.h"

#include <CustomPostFX/CustomPostFXTypeIds.h>

#include <AzCore/Serialization/SerializeContext.h>

#include <Atom/RPI.Public/FeatureProcessorFactory.h>
#include <Atom/RPI.Public/Pass/PassSystemInterface.h>

#include <Render/CustomPostFXFeatureProcessor.h>
#include <Render/Passes/CustomPostFXComputePass.h>

namespace CustomPostFX
{
    AZ_COMPONENT_IMPL(CustomPostFXSystemComponent, "CustomPostFXSystemComponent",
        CustomPostFXSystemComponentTypeId);

    void CustomPostFXSystemComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXSystemComponent, AZ::Component>()
                ->Version(0)
                ;
        }

        CustomPostFXFeatureProcessor::Reflect(context);
        CustomPostFXEffectMetadata::Reflect(context);
        CustomPostFXPropertyValue::Reflect(context);
    }

    void CustomPostFXSystemComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("CustomPostFXSystemService"));
    }

    void CustomPostFXSystemComponent::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("CustomPostFXSystemService"));
    }

    void CustomPostFXSystemComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        required.push_back(AZ_CRC_CE("RPISystem"));
    }

    void CustomPostFXSystemComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
    }

    CustomPostFXSystemComponent::CustomPostFXSystemComponent()
    {
        if (CustomPostFXInterface::Get() == nullptr)
        {
            CustomPostFXInterface::Register(this);
        }
    }

    CustomPostFXSystemComponent::~CustomPostFXSystemComponent()
    {
        if (CustomPostFXInterface::Get() == this)
        {
            CustomPostFXInterface::Unregister(this);
        }
    }

    void CustomPostFXSystemComponent::Init()
    {
    }

    void CustomPostFXSystemComponent::Activate()
    {
        CustomPostFXRequestBus::Handler::BusConnect();

        auto* passSystem = AZ::RPI::PassSystemInterface::Get();
        AZ_Assert(passSystem, "Cannot get the pass system.");
        passSystem->AddPassCreator(AZ::Name("CustomPostFXComputePass"), &CustomPostFXComputePass::Create);
        m_loadTemplatesHandler = AZ::RPI::PassSystemInterface::OnReadyLoadTemplatesEvent::Handler(
            [this]()
            {
                LoadPassTemplateMappings();
            });
        passSystem->ConnectEvent(m_loadTemplatesHandler);

        AZ::RPI::FeatureProcessorFactory::Get()->RegisterFeatureProcessor<CustomPostFXFeatureProcessor>();
    }

    void CustomPostFXSystemComponent::Deactivate()
    {
        m_loadTemplatesHandler.Disconnect();
        AZ::RPI::FeatureProcessorFactory::Get()->UnregisterFeatureProcessor<CustomPostFXFeatureProcessor>();

        CustomPostFXRequestBus::Handler::BusDisconnect();
    }

    void CustomPostFXSystemComponent::LoadPassTemplateMappings()
    {
        AZ::RPI::PassSystemInterface::Get()->LoadPassTemplateMappings("Passes/CustomPostFX/PassTemplates.azasset");
    }

} // namespace CustomPostFX
