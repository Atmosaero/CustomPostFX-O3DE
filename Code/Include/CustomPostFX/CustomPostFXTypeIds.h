
#pragma once

namespace CustomPostFX
{
    // System Component TypeIds
    inline constexpr const char* CustomPostFXSystemComponentTypeId = "{6DB48DED-1F22-4107-AAB0-DC4C28A99404}";
    inline constexpr const char* CustomPostFXEditorSystemComponentTypeId = "{F7D552DE-34F4-4F7C-871C-31AB96A8280E}";

    // Module derived classes TypeIds
    inline constexpr const char* CustomPostFXModuleInterfaceTypeId = "{13D10EC9-42F7-4002-BFD0-C693FF4832BA}";
    inline constexpr const char* CustomPostFXModuleTypeId = "{EB95991C-3B0F-4FCB-A1EE-51778CEAF8D9}";
    // The Editor Module by default is mutually exclusive with the Client Module
    // so they use the Same TypeId
    inline constexpr const char* CustomPostFXEditorModuleTypeId = CustomPostFXModuleTypeId;

    // Interface TypeIds
    inline constexpr const char* CustomPostFXRequestsTypeId = "{447FE924-1031-4EC7-970E-BF3377A9AF06}";
} // namespace CustomPostFX
