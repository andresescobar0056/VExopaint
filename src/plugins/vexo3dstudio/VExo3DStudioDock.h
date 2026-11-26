/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef VEXO_3D_STUDIO_DOCK_H
#define VEXO_3D_STUDIO_DOCK_H

#include <QDockWidget>
#include <QImage>
#include <QMatrix4x4>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>
#include <QPointer>
#include <QVector3D>
#include <QVector>
#include <kis_mainwindow_observer.h>

class KisViewManager;

struct VExoMeshTriangle {
    QVector3D v0, v1, v2;
    QVector3D normal;
};

class VExo3DViewport : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT
public:
    explicit VExo3DViewport(QWidget *parent = nullptr);

    bool loadObjFile(const QString &filePath, QString *errorOut = nullptr);
    void loadProceduralMannequin();
    void loadProceduralHead();
    void setLightAzimuth(float deg);
    void setLightElevation(float deg);
    void resetCamera();
    QImage renderToImage(bool extractLinesAndTones);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void addBox(const QVector3D &center, const QVector3D &halfExtents);
    void normalizeMesh();

    QVector<VExoMeshTriangle> m_triangles;
    float m_yaw = 25.0f;
    float m_pitch = 18.0f;
    float m_distance = 3.8f;
    float m_lightAzimuth = 45.0f;
    float m_lightElevation = 40.0f;
    QPoint m_lastMouse;
};

class VExo3DStudioDock : public QDockWidget, public KisMainwindowObserver
{
    Q_OBJECT
public:
    VExo3DStudioDock();
    QString observerName() override { return QStringLiteral("VExo3DStudioDock"); }
    void setCanvas(KoCanvasBase *canvas) override;
    void unsetCanvas() override {}
    void setViewManager(KisViewManager *kisview) override;

private Q_SLOTS:
    void onImportObj();
    void onProjectToLayer(bool ltConversion);

private:
    QPointer<KisViewManager> m_viewManager;
    VExo3DViewport *m_viewport = nullptr;
};

#endif // VEXO_3D_STUDIO_DOCK_H
