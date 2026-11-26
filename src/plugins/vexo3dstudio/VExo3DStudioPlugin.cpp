/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExo3DStudioPlugin.h"
#include "VExo3DStudioDock.h"

#include <kpluginfactory.h>
#include <KoDockFactoryBase.h>
#include <KoDockRegistry.h>

K_PLUGIN_FACTORY_WITH_JSON(VExo3DStudioPluginFactory,
                           "vexo_3dstudio.json",
                           registerPlugin<VExo3DStudioPlugin>();)

class VExo3DStudioDockFactory : public KoDockFactoryBase
{
public:
    QString id() const override { return QStringLiteral("VExo3DStudio"); }
    int priority() const override { return HIGHEST_PRIORITY; }
    Qt::DockWidgetArea defaultDockWidgetArea() const { return Qt::RightDockWidgetArea; }
    DockPosition defaultDockPosition() const override { return DockMinimized; }

    QDockWidget *createDockWidget() override
    {
        auto *dock = new VExo3DStudioDock();
        dock->setObjectName(id());
        return dock;
    }
};

VExo3DStudioPlugin::VExo3DStudioPlugin(QObject *parent, const QVariantList &)
    : QObject(parent)
{
    KoDockRegistry::instance()->add(new VExo3DStudioDockFactory());
}

VExo3DStudioPlugin::~VExo3DStudioPlugin() = default;

#include "VExo3DStudioPlugin.moc"
