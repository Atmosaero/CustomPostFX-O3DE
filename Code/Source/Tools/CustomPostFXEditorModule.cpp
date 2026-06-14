
#include <CustomPostFX/CustomPostFXTypeIds.h>
#include <CustomPostFXModuleInterface.h>
#include "CustomPostFXEditorSystemComponent.h"
#include "Components/EditorCustomPostFXComponent.h"

namespace CustomPostFX
{
    class CustomPostFXEditorModule
        : public CustomPostFXModuleInterface
    {
    public:
        AZ_RTTI(CustomPostFXEditorModule, CustomPostFXEditorModuleTypeId, CustomPostFXModuleInterface);
        AZ_CLASS_ALLOCATOR(CustomPostFXEditorModule, AZ::SystemAllocator);

        CustomPostFXEditorModule()
        {
            // Push results of [MyComponent]::CreateDescriptor() into m_descriptors here.
            // Add ALL components descriptors associated with this gem to m_descriptors.
            // This will associate the AzTypeInfo information for the components with the the SerializeContext, BehaviorContext and EditContext.
            // This happens through the [MyComponent]::Reflect() function.
            m_descriptors.insert(m_descriptors.end(), {
                CustomPostFXEditorSystemComponent::CreateDescriptor(),
                CustomPostFXComponent::CreateDescriptor(),
                EditorCustomPostFXComponent::CreateDescriptor(),
            });
        }

        /**
         * Add required SystemComponents to the SystemEntity.
         * Non-SystemComponents should not be added here
         */
        AZ::ComponentTypeList GetRequiredSystemComponents() const override
        {
            return AZ::ComponentTypeList {
                azrtti_typeid<CustomPostFXEditorSystemComponent>(),
            };
        }
    };
}// namespace CustomPostFX

#if defined(O3DE_GEM_NAME)
AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME, _Editor), CustomPostFX::CustomPostFXEditorModule)
#else
AZ_DECLARE_MODULE_CLASS(Gem_CustomPostFX_Editor, CustomPostFX::CustomPostFXEditorModule)
#endif
