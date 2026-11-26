/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_TABLET_DIAG_DOCK_H
#define VEXO_TABLET_DIAG_DOCK_H

#include <QDockWidget>
#include <QLabel>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QVector>
#include <QWidget>
#include <kis_mainwindow_observer.h>

class VExoTabletCanvasPad : public QWidget
{
    Q_OBJECT
public:
    explicit VExoTabletCanvasPad(QWidget *parent = nullptr);
    void clearHistory();

Q_SIGNALS:
    void telemetryUpdated(const QString &source,
                          double x, double y,
                          double pressure,
                          int xTilt, int yTilt,
                          double rotation,
                          const QString &pointerType,
                          Qt::MouseButtons buttons,
                          bool inProximity);

protected:
    void tabletEvent(QTabletEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    struct Sample {
        QPointF pos;
        double pressure;
        bool isTablet;
    };
    QVector<Sample> m_samples;
};

class VExoTabletDiagDock : public QDockWidget, public KisMainwindowObserver
{
    Q_OBJECT
public:
    VExoTabletDiagDock();
    QString observerName() override { return QStringLiteral("VExoTabletDiagDock"); }
    void setCanvas(KoCanvasBase *canvas) override;
    void unsetCanvas() override {}
    void setViewManager(KisViewManager *kisview) override;

private Q_SLOTS:
    void onTelemetry(const QString &source,
                     double x, double y,
                     double pressure,
                     int xTilt, int yTilt,
                     double rotation,
                     const QString &pointerType,
                     Qt::MouseButtons buttons,
                     bool inProximity);
    void clearDiagnostics();

private:
    QLabel *m_lblSource = nullptr;
    QLabel *m_lblCoords = nullptr;
    QLabel *m_lblPressure = nullptr;
    QLabel *m_lblTilt = nullptr;
    QLabel *m_lblRotation = nullptr;
    QLabel *m_lblPointer = nullptr;
    QLabel *m_lblButtons = nullptr;
    QProgressBar *m_pressureBar = nullptr;
    VExoTabletCanvasPad *m_pad = nullptr;
    QPlainTextEdit *m_log = nullptr;
    int m_eventCount = 0;
};

#endif // VEXO_TABLET_DIAG_DOCK_H
