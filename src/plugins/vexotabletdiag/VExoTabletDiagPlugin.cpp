/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExoTabletDiagPlugin.h"
#include "VExoTabletDiagDock.h"

#include <kpluginfactory.h>
#include <KoDockFactoryBase.h>
#include <KoDockRegistry.h>

K_PLUGIN_FACTORY_WITH_JSON(VExoTabletDiagPluginFactory,
                           "vexo_tabletdiag.json",
                           registerPlugin<VExoTabletDiagPlugin>();)

class VExoTabletDiagDockFactory : public KoDockFactoryBase
{
public:
    QString id() const override { return QStringLiteral("VExoTabletDiagnostics"); }
    int priority() const override { return HIGHEST_PRIORITY; }
    Qt::DockWidgetArea defaultDockWidgetArea() const { return Qt::RightDockWidgetArea; }
    DockPosition defaultDockPosition() const override { return DockMinimized; }

    QDockWidget *createDockWidget() override
    {
        auto *dock = new VExoTabletDiagDock();
        dock->setObjectName(id());
        dock->setProperty("ShowOnWelcomePage", true);
        return dock;
    }
};

VExoTabletDiagPlugin::VExoTabletDiagPlugin(QObject *parent, const QVariantList &)
    : QObject(parent)
{
    KoDockRegistry::instance()->add(new VExoTabletDiagDockFactory());
}

VExoTabletDiagPlugin::~VExoTabletDiagPlugin() = default;

#include "VExoTabletDiagPlugin.moc"
