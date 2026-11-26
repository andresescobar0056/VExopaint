/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include <KisImportExportFilter.h>
#include <KisExportCheckRegistry.h>
#include <KisDocument.h>
#include <kis_image.h>
#include <kpluginfactory.h>
#include "kra_converter.h"

class VExoExport : public KisImportExportFilter
{
    Q_OBJECT
public:
    VExoExport(QObject *parent, const QVariantList &) : KisImportExportFilter(parent) {}
    ~VExoExport() override = default;

    KisImportExportErrorCode convert(KisDocument *document, QIODevice *io, KisPropertiesConfigurationSP) override
    {
        KisImageSP image = document->savingImage();
        KIS_ASSERT_RECOVER_RETURN_VALUE(image, ImportExportCodes::InternalError);
        KraConverter converter(document, updater());
        return converter.buildFile(io, filename(), !document->isAutosaving());
    }

    void initializeCapabilities() override
    {
        Q_FOREACH (const QString &id, KisExportCheckRegistry::instance()->keys()) {
            KisExportCheckFactory *factory = KisExportCheckRegistry::instance()->get(id);
            addCapability(factory->create(KisExportCheckBase::SUPPORTED));
        }
    }

    QString verify(const QString &fileName) const override
    {
        QString error = KisImportExportFilter::verify(fileName);
        if (error.isEmpty()) {
            return KisImportExportFilter::verifyZiPBasedFiles(
                fileName,
                QStringList() << "mimetype" << "documentinfo.xml" << "maindoc.xml" << "preview.png");
        }
        return error;
    }

    bool exportSupportsGuides() const override { return true; }
};

K_PLUGIN_FACTORY_WITH_JSON(VExoExportFactory, "vexo_export.json", registerPlugin<VExoExport>();)

#include "vexo_export.moc"
