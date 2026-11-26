/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_COMIC_DOCK_H
#define VEXO_COMIC_DOCK_H

#include <QDockWidget>
#include <QPointer>
#include <QSpinBox>
#include <kis_mainwindow_observer.h>

class KisViewManager;

class VExoComicDock : public QDockWidget, public KisMainwindowObserver
{
    Q_OBJECT
public:
    VExoComicDock();
    QString observerName() override { return QStringLiteral("VExoComicDock"); }
    void setCanvas(KoCanvasBase *canvas) override;
    void unsetCanvas() override {}
    void setViewManager(KisViewManager *kisview) override;

private Q_SLOTS:
    void onCreatePanelGrid();
    void onInsertSpeechBalloon();
    void onGenerateScreentone();
    void onExportWebtoonSlices();

private:
    QPointer<KisViewManager> m_viewManager;
    QSpinBox *m_spinRows = nullptr;
    QSpinBox *m_spinCols = nullptr;
    QSpinBox *m_spinGutter = nullptr;
    QSpinBox *m_spinSliceHeight = nullptr;
};

#endif // VEXO_COMIC_DOCK_H
