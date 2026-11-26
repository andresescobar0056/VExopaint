/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExoComicPlugin.h"
#include "VExoComicDock.h"

#include <kpluginfactory.h>
#include <KoDockFactoryBase.h>
#include <KoDockRegistry.h>

K_PLUGIN_FACTORY_WITH_JSON(VExoComicPluginFactory,
                           "vexo_comic.json",
                           registerPlugin<VExoComicPlugin>();)

class VExoComicDockFactory : public KoDockFactoryBase
{
public:
    QString id() const override { return QStringLiteral("VExoComicWebtoon"); }
    int priority() const override { return HIGHEST_PRIORITY; }
    Qt::DockWidgetArea defaultDockWidgetArea() const { return Qt::RightDockWidgetArea; }
    DockPosition defaultDockPosition() const override { return DockMinimized; }

    QDockWidget *createDockWidget() override
    {
        auto *dock = new VExoComicDock();
        dock->setObjectName(id());
        return dock;
    }
};

VExoComicPlugin::VExoComicPlugin(QObject *parent, const QVariantList &)
    : QObject(parent)
{
    KoDockRegistry::instance()->add(new VExoComicDockFactory());
}

VExoComicPlugin::~VExoComicPlugin() = default;

#include "VExoComicPlugin.moc"
