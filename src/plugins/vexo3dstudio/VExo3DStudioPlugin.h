/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_3D_STUDIO_PLUGIN_H
#define VEXO_3D_STUDIO_PLUGIN_H

#include <QObject>
#include <QVariant>

class VExo3DStudioPlugin : public QObject
{
    Q_OBJECT
public:
    VExo3DStudioPlugin(QObject *parent, const QVariantList &);
    ~VExo3DStudioPlugin() override;
};

#endif // VEXO_3D_STUDIO_PLUGIN_H
