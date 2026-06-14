
#include <CustomPostFX/CustomPostFXTypeIds.h>
#include <CustomPostFXModuleInterface.h>
#include "CustomPostFXSystemComponent.h"

#include <AzCore/RTTI/RTTI.h>

#include <Components/CustomPostFXComponent.h>

namespace CustomPostFX
{
    class CustomPostFXModule
        : public CustomPostFXModuleInterface
    {
    public:
        AZ_RTTI(CustomPostFXModule, CustomPostFXModuleTypeId, CustomPostFXModuleInterface);
        AZ_CLASS_ALLOCATOR(CustomPostFXModule, AZ::SystemAllocator);

        CustomPostFXModule()
        {
            m_descriptors.insert(m_descriptors.end(),
                {
                    CustomPostFXSystemComponent::CreateDescriptor(),
                    CustomPostFXComponent::CreateDescriptor(),
                });
        }

        AZ::ComponentTypeList GetRequiredSystemComponents() const
        {
            return AZ::ComponentTypeList{ azrtti_typeid<CustomPostFXSystemComponent>() };
        }
    };
}// namespace CustomPostFX

#if defined(O3DE_GEM_NAME)
AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME), CustomPostFX::CustomPostFXModule)
#else
AZ_DECLARE_MODULE_CLASS(Gem_CustomPostFX, CustomPostFX::CustomPostFXModule)
#endif
