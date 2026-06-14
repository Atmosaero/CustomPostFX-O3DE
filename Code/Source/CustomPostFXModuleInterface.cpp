
#include "CustomPostFXModuleInterface.h"
#include <AzCore/Memory/Memory.h>

#include <CustomPostFX/CustomPostFXTypeIds.h>

#include <Clients/CustomPostFXSystemComponent.h>

namespace CustomPostFX
{
    AZ_TYPE_INFO_WITH_NAME_IMPL(CustomPostFXModuleInterface,
        "CustomPostFXModuleInterface", CustomPostFXModuleInterfaceTypeId);
    AZ_RTTI_NO_TYPE_INFO_IMPL(CustomPostFXModuleInterface, AZ::Module);
    AZ_CLASS_ALLOCATOR_IMPL(CustomPostFXModuleInterface, AZ::SystemAllocator);

    CustomPostFXModuleInterface::CustomPostFXModuleInterface()
    {
        // Push results of [MyComponent]::CreateDescriptor() into m_descriptors here.
        // Add ALL components descriptors associated with this gem to m_descriptors.
        // This will associate the AzTypeInfo information for the components with the the SerializeContext, BehaviorContext and EditContext.
        // This happens through the [MyComponent]::Reflect() function.
        m_descriptors.insert(m_descriptors.end(), {
            CustomPostFXSystemComponent::CreateDescriptor(),
            });
    }

    AZ::ComponentTypeList CustomPostFXModuleInterface::GetRequiredSystemComponents() const
    {
        return AZ::ComponentTypeList{
            azrtti_typeid<CustomPostFXSystemComponent>(),
        };
    }
} // namespace CustomPostFX
