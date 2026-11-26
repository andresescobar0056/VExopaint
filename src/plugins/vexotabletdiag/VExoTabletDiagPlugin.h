/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_TABLET_DIAG_PLUGIN_H
#define VEXO_TABLET_DIAG_PLUGIN_H

#include <QObject>
#include <QVariant>

class VExoTabletDiagPlugin : public QObject
{
    Q_OBJECT
public:
    VExoTabletDiagPlugin(QObject *parent, const QVariantList &);
    ~VExoTabletDiagPlugin() override;
};

#endif // VEXO_TABLET_DIAG_PLUGIN_H
