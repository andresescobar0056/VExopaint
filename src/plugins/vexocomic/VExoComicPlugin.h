/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_COMIC_PLUGIN_H
#define VEXO_COMIC_PLUGIN_H

#include <QObject>
#include <QVariant>

class VExoComicPlugin : public QObject
{
    Q_OBJECT
public:
    VExoComicPlugin(QObject *parent, const QVariantList &);
    ~VExoComicPlugin() override;
};

#endif // VEXO_COMIC_PLUGIN_H
