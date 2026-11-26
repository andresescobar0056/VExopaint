/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include <KisImportExportFilter.h>
#include <KisDocument.h>
#include <kis_image.h>
#include <kpluginfactory.h>
#include "kra_converter.h"

class VExoImport : public KisImportExportFilter
{
    Q_OBJECT
public:
    VExoImport(QObject *parent, const QVariantList &) : KisImportExportFilter(parent) {}
    ~VExoImport() override = default;

    KisImportExportErrorCode convert(KisDocument *document, QIODevice *io, KisPropertiesConfigurationSP) override
    {
        KraConverter converter(document);
        KisImportExportErrorCode result = converter.buildImage(io);
        if (result.isOk()) {
            KisNodeSP activeNode = !converter.activeNodes().isEmpty() ? converter.activeNodes().first() : nullptr;
            document->setCurrentImage(converter.image(), true, activeNode);
            if (!converter.assistants().isEmpty()) {
                document->setAssistants(converter.assistants());
            }
            if (!converter.storyboardItemList().isEmpty()) {
                document->setStoryboardItemList(converter.storyboardItemList(), true);
            }
            if (!converter.storyboardCommentList().isEmpty()) {
                document->setStoryboardCommentList(converter.storyboardCommentList(), true);
            }
        }
        return result;
    }
};

K_PLUGIN_FACTORY_WITH_JSON(VExoImportFactory, "vexo_import.json", registerPlugin<VExoImport>();)

#include "vexo_import.moc"
