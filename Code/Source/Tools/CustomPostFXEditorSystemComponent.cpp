/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/IO/SystemFile.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/std/string/conversions.h>
#include "CustomPostFXEditorSystemComponent.h"

#include <CustomPostFX/CustomPostFXTypeIds.h>

#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QVBoxLayout>

namespace CustomPostFX
{
    namespace
    {
        AZStd::string ReplaceExtension(AZStd::string_view path, AZStd::string_view extension)
        {
            const size_t extensionPosition = path.find_last_of('.');
            const size_t separatorPosition = path.find_last_of("/\\");
            const size_t baseLength = extensionPosition != AZStd::string_view::npos &&
                    (separatorPosition == AZStd::string_view::npos || extensionPosition > separatorPosition)
                ? extensionPosition
                : path.size();
            AZStd::string result(path.substr(0, baseLength));
            result.append(extension.data(), extension.size());
            return result;
        }

        AZStd::string GetStem(AZStd::string_view path)
        {
            const size_t separatorPosition = path.find_last_of("/\\");
            const size_t stemPosition = separatorPosition == AZStd::string_view::npos ? 0 : separatorPosition + 1;
            const size_t extensionPosition = path.find_last_of('.');
            const size_t stemLength = extensionPosition != AZStd::string_view::npos && extensionPosition > stemPosition
                ? extensionPosition - stemPosition
                : path.size() - stemPosition;
            return AZStd::string(path.substr(stemPosition, stemLength));
        }

        AZStd::string GenerateShaderDescriptor(AZStd::string_view effectName)
        {
            return AZStd::string::format(
                "{\n"
                "    \"Source\": \"%.*s.azsl\",\n"
                "    \"ProgramSettings\": {\n"
                "        \"EntryPoints\": [\n"
                "            {\n"
                "                \"name\": \"MainCS\",\n"
                "                \"type\": \"Compute\"\n"
                "            }\n"
                "        ]\n"
                "    }\n"
                "}\n",
                aznumeric_cast<int>(effectName.size()), effectName.data());
        }

        constexpr AZStd::string_view AzslTemplate =
            "#include <Atom/Features/SrgSemantics.azsli>\n"
            "\n"
            "ShaderResourceGroup PassSrg : SRG_PerPass\n"
            "{\n"
            "    RWTexture2D<float4> m_inputOutput;\n"
            "    float m_amount;\n"
            "}\n"
            "\n"
            "float4 ProcessPixel(float4 color, uint2 position, uint2 dimensions)\n"
            "{\n"
            "    return color;\n"
            "}\n"
            "\n"
            "[numthreads(8, 8, 1)]\n"
            "void MainCS(uint3 dispatchId : SV_DispatchThreadID)\n"
            "{\n"
            "    uint width;\n"
            "    uint height;\n"
            "    PassSrg::m_inputOutput.GetDimensions(width, height);\n"
            "\n"
            "    if (dispatchId.x >= width || dispatchId.y >= height)\n"
            "    {\n"
            "        return;\n"
            "    }\n"
            "\n"
            "    const uint2 position = dispatchId.xy;\n"
            "    const uint2 dimensions = uint2(width, height);\n"
            "    const float4 originalColor = PassSrg::m_inputOutput[position];\n"
            "    const float4 processedColor = ProcessPixel(originalColor, position, dimensions);\n"
            "    PassSrg::m_inputOutput[position] = lerp(originalColor, processedColor, saturate(PassSrg::m_amount));\n"
            "}\n";

        constexpr AZStd::string_view MetadataTemplate =
            "{\n"
            "    \"Properties\": [\n"
            "        {\n"
            "            \"Name\": \"m_amount\",\n"
            "            \"DisplayName\": \"Amount\",\n"
            "            \"Type\": \"Float\",\n"
            "            \"Default\": 1.0,\n"
            "            \"Min\": 0.0,\n"
            "            \"Max\": 1.0\n"
            "        }\n"
            "    ]\n"
            "}\n";
    }

    AZ_COMPONENT_IMPL(CustomPostFXEditorSystemComponent, "CustomPostFXEditorSystemComponent",
        CustomPostFXEditorSystemComponentTypeId, BaseSystemComponent);

    void CustomPostFXEditorSystemComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<CustomPostFXEditorSystemComponent, CustomPostFXSystemComponent>()
                ->Version(0);
        }
    }

    CustomPostFXEditorSystemComponent::CustomPostFXEditorSystemComponent() = default;

    CustomPostFXEditorSystemComponent::~CustomPostFXEditorSystemComponent() = default;

    void CustomPostFXEditorSystemComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        BaseSystemComponent::GetProvidedServices(provided);
        provided.push_back(AZ_CRC_CE("CustomPostFXSystemEditorService"));
    }

    void CustomPostFXEditorSystemComponent::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        BaseSystemComponent::GetIncompatibleServices(incompatible);
        incompatible.push_back(AZ_CRC_CE("CustomPostFXSystemEditorService"));
    }

    void CustomPostFXEditorSystemComponent::GetRequiredServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        BaseSystemComponent::GetRequiredServices(required);
    }

    void CustomPostFXEditorSystemComponent::GetDependentServices([[maybe_unused]] AZ::ComponentDescriptor::DependencyArrayType& dependent)
    {
        BaseSystemComponent::GetDependentServices(dependent);
    }

    void CustomPostFXEditorSystemComponent::Activate()
    {
        CustomPostFXSystemComponent::Activate();
        AzToolsFramework::EditorEvents::Bus::Handler::BusConnect();
        AzToolsFramework::AssetBrowser::AssetBrowserInteractionNotificationBus::Handler::BusConnect();
    }

    void CustomPostFXEditorSystemComponent::Deactivate()
    {
        AzToolsFramework::AssetBrowser::AssetBrowserInteractionNotificationBus::Handler::BusDisconnect();
        AzToolsFramework::EditorEvents::Bus::Handler::BusDisconnect();
        CustomPostFXSystemComponent::Deactivate();
    }

    void CustomPostFXEditorSystemComponent::AddSourceFileCreators(
        const char* fullSourceFolderName,
        [[maybe_unused]] const AZ::Uuid& sourceUUID,
        AzToolsFramework::AssetBrowser::SourceFileCreatorList& creators)
    {
        if (fullSourceFolderName == nullptr || fullSourceFolderName[0] == '\0')
        {
            return;
        }

        creators.emplace_back(
            "CustomPostFX.Effect",
            "PostFX Effect",
            QIcon(),
            [this](const AZStd::string& sourceFolderName, [[maybe_unused]] const AZ::Uuid& creatorSourceUuid)
            {
                QDialog dialog(QApplication::activeWindow());
                dialog.setWindowTitle(QObject::tr("Create PostFX Effect"));
                dialog.setModal(true);

                auto* layout = new QVBoxLayout(&dialog);
                auto* nameEdit = new QLineEdit(QString::fromUtf8(DefaultEffectName), &dialog);
                nameEdit->setFixedWidth(320);
                auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
                layout->addWidget(new QLabel(QObject::tr("Effect name:"), &dialog));
                layout->addWidget(nameEdit);
                layout->addWidget(buttons);
                layout->setSizeConstraint(QLayout::SetFixedSize);

                QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
                QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
                nameEdit->selectAll();
                nameEdit->setFocus();

                if (dialog.exec() != QDialog::Accepted)
                {
                    return;
                }

                const QString effectName = nameEdit->text().trimmed();
                if (effectName.isEmpty())
                {
                    return;
                }

                bool containsInvalidCharacter = false;
                for (const QChar character : QStringLiteral("<>:\"/\\|?*"))
                {
                    containsInvalidCharacter |= effectName.contains(character);
                }
                if (containsInvalidCharacter)
                {
                    QMessageBox::warning(nullptr, QObject::tr("Custom PostFX"), QObject::tr("The effect name contains invalid filename characters."));
                    return;
                }

                AZStd::string normalizedDirectory = sourceFolderName;
                if (!normalizedDirectory.empty() && normalizedDirectory.back() != '/' && normalizedDirectory.back() != '\\')
                {
                    normalizedDirectory.push_back('/');
                }

                const QByteArray effectNameUtf8 = effectName.toUtf8();
                const AZStd::string sourceFilepath = AZStd::string::format(
                    "%s%.*s%s",
                    normalizedDirectory.c_str(),
                    effectNameUtf8.size(),
                    effectNameUtf8.constData(),
                    AzslExtension);
                const AZStd::string shaderFilepath = ReplaceExtension(sourceFilepath, ShaderExtension);
                const AZStd::string metadataFilepath = ReplaceExtension(sourceFilepath, MetadataExtension);
                if (AZ::IO::SystemFile::Exists(sourceFilepath.c_str()) ||
                    AZ::IO::SystemFile::Exists(shaderFilepath.c_str()) ||
                    AZ::IO::SystemFile::Exists(metadataFilepath.c_str()))
                {
                    QMessageBox::warning(nullptr, QObject::tr("Custom PostFX"), QObject::tr("An effect with this name already exists."));
                    return;
                }

                const AZ::Outcome<void, AZStd::string> createResult = CreateEffectFiles(sourceFilepath);
                if (!createResult.IsSuccess())
                {
                    AZ_Error("CustomPostFX", false, "Failed to create effect '%s': %s",
                        sourceFilepath.c_str(), createResult.GetError().c_str());
                    QMessageBox::critical(nullptr, QObject::tr("Custom PostFX"), QString::fromUtf8(createResult.GetError().c_str()));
                    return;
                }

                AzToolsFramework::AssetBrowser::AssetBrowserFileCreationNotificationBus::Event(
                    AzToolsFramework::AssetBrowser::AssetBrowserFileCreationNotifications::FileCreationNotificationBusId,
                    &AzToolsFramework::AssetBrowser::AssetBrowserFileCreationNotifications::HandleAssetCreatedInEditor,
                    AZStd::string_view(shaderFilepath),
                    AZ::Crc32(),
                    false);
            });
    }

    AZ::Outcome<void, AZStd::string> CustomPostFXEditorSystemComponent::CreateEffectFiles(AZStd::string_view sourceFilepath) const
    {
        const AZStd::string effectName = GetStem(sourceFilepath);
        const AZStd::string shaderContents = GenerateShaderDescriptor(effectName);
        const AZStd::string shaderFilepath = ReplaceExtension(sourceFilepath, ShaderExtension);
        const AZStd::string metadataFilepath = ReplaceExtension(sourceFilepath, MetadataExtension);

        if (auto result = SaveTextFile(shaderFilepath, shaderContents); !result.IsSuccess())
        {
            return result;
        }
        if (auto result = SaveTextFile(sourceFilepath, AzslTemplate); !result.IsSuccess())
        {
            return result;
        }
        return SaveTextFile(metadataFilepath, MetadataTemplate);
    }

    AZ::Outcome<void, AZStd::string> CustomPostFXEditorSystemComponent::SaveTextFile(
        AZStd::string_view fullFilepath, AZStd::string_view contents) const
    {
        const AZStd::string filepath(fullFilepath);
        AZ::IO::SystemFile file;
        if (!file.Open(filepath.c_str(), AZ::IO::SystemFile::SF_OPEN_CREATE | AZ::IO::SystemFile::SF_OPEN_WRITE_ONLY))
        {
            return AZ::Failure(AZStd::string::format("Could not open '%s' for writing.", filepath.c_str()));
        }

        const AZ::IO::SystemFile::SizeType bytesWritten = file.Write(contents.data(), contents.size());
        if (bytesWritten != contents.size())
        {
            return AZ::Failure(AZStd::string::format(
                "Expected to write %zu bytes to '%s', wrote %llu bytes.",
                contents.size(), filepath.c_str(), aznumeric_cast<unsigned long long>(bytesWritten)));
        }
        return AZ::Success();
    }

} // namespace CustomPostFX
