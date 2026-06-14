
#pragma once

#include <CustomPostFX/CustomPostFXTypeIds.h>

#include <AzCore/EBus/EBus.h>
#include <AzCore/Interface/Interface.h>

namespace CustomPostFX
{
    class CustomPostFXRequests
    {
    public:
        AZ_RTTI(CustomPostFXRequests, CustomPostFXRequestsTypeId);
        virtual ~CustomPostFXRequests() = default;
        // Put your public methods here
    };

    class CustomPostFXBusTraits
        : public AZ::EBusTraits
    {
    public:
        //////////////////////////////////////////////////////////////////////////
        // EBusTraits overrides
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Single;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::Single;
        //////////////////////////////////////////////////////////////////////////
    };

    using CustomPostFXRequestBus = AZ::EBus<CustomPostFXRequests, CustomPostFXBusTraits>;
    using CustomPostFXInterface = AZ::Interface<CustomPostFXRequests>;

} // namespace CustomPostFX
