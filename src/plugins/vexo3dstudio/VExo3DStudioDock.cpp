/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExo3DStudioDock.h"

#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPushButton>
#include <QSlider>
#include <QTextStream>
#include <QVBoxLayout>
#include <QWheelEvent>
#include <QtMath>
#include <klocalizedstring.h>

#include <KisViewManager.h>
#include <kis_image.h>
#include <kis_group_layer.h>
#include <kis_paint_device.h>
#include <kis_paint_layer.h>
#include <kis_node_manager.h>
#include <KoColorSpaceRegistry.h>

VExo3DViewport::VExo3DViewport(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setMinimumSize(240, 220);
    loadProceduralMannequin();
}

void VExo3DViewport::addBox(const QVector3D &c, const QVector3D &h)
{
    const QVector3D p[8] = {
        {c.x() - h.x(), c.y() - h.y(), c.z() - h.z()},
        {c.x() + h.x(), c.y() - h.y(), c.z() - h.z()},
        {c.x() + h.x(), c.y() + h.y(), c.z() - h.z()},
        {c.x() - h.x(), c.y() + h.y(), c.z() - h.z()},
        {c.x() - h.x(), c.y() - h.y(), c.z() + h.z()},
        {c.x() + h.x(), c.y() - h.y(), c.z() + h.z()},
        {c.x() + h.x(), c.y() + h.y(), c.z() + h.z()},
        {c.x() - h.x(), c.y() + h.y(), c.z() + h.z()},
    };
    const int faces[12][3] = {
        {4,5,6}, {4,6,7}, {1,0,3}, {1,3,2},
        {0,4,7}, {0,7,3}, {5,1,2}, {5,2,6},
        {7,6,2}, {7,2,3}, {0,1,5}, {0,5,4}
    };
    for (int i = 0; i < 12; ++i) {
        QVector3D a = p[faces[i][0]];
        QVector3D b = p[faces[i][1]];
        QVector3D d = p[faces[i][2]];
        QVector3D n = QVector3D::crossProduct(b - a, d - a).normalized();
        m_triangles.append({a, b, d, n});
    }
}

void VExo3DViewport::loadProceduralMannequin()
{
    m_triangles.clear();
    // Articulated proportional figure (head, neck, torso, pelvis, arms, legs)
    addBox({0.0f, 1.45f, 0.0f}, {0.16f, 0.20f, 0.17f});   // Head
    addBox({0.0f, 1.18f, 0.0f}, {0.07f, 0.09f, 0.07f});   // Neck
    addBox({0.0f, 0.72f, 0.0f}, {0.28f, 0.38f, 0.15f});   // Torso
    addBox({0.0f, 0.22f, 0.0f}, {0.24f, 0.14f, 0.14f});   // Pelvis
    addBox({-0.42f, 0.80f, 0.0f}, {0.08f, 0.26f, 0.08f}); // L Upper Arm
    addBox({-0.44f, 0.34f, 0.04f}, {0.07f, 0.24f, 0.07f});// L Forearm
    addBox({0.42f, 0.80f, 0.0f}, {0.08f, 0.26f, 0.08f});  // R Upper Arm
    addBox({0.44f, 0.34f, 0.04f}, {0.07f, 0.24f, 0.07f}); // R Forearm
    addBox({-0.14f, -0.22f, 0.0f}, {0.10f, 0.32f, 0.10f});// L Thigh
    addBox({-0.14f, -0.82f, 0.0f}, {0.08f, 0.30f, 0.08f});// L Shin
    addBox({0.14f, -0.22f, 0.0f}, {0.10f, 0.32f, 0.10f}); // R Thigh
    addBox({0.14f, -0.82f, 0.0f}, {0.08f, 0.30f, 0.08f}); // R Shin
    normalizeMesh();
    update();
}

void VExo3DViewport::loadProceduralHead()
{
    m_triangles.clear();
    addBox({0.0f, 0.15f, 0.0f}, {0.42f, 0.50f, 0.45f});   // Cranium
    addBox({0.0f, -0.35f, 0.08f}, {0.32f, 0.22f, 0.32f}); // Jaw
    addBox({0.0f, -0.05f, 0.48f}, {0.07f, 0.14f, 0.10f}); // Nose bridge
    addBox({0.0f, -0.68f, -0.05f}, {0.18f, 0.22f, 0.18f});// Neck
    normalizeMesh();
    update();
}

bool VExo3DViewport::loadObjFile(const QString &filePath, QString *errorOut)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errorOut) *errorOut = file.errorString();
        return false;
    }
    QVector<QVector3D> verts;
    QVector<VExoMeshTriangle> tris;
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.startsWith(QLatin1String("v "))) {
            const QStringList p = line.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            if (p.size() >= 4) {
                verts.append({p[1].toFloat(), p[2].toFloat(), p[3].toFloat()});
            }
        } else if (line.startsWith(QLatin1String("f "))) {
            const QStringList p = line.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            QVector<int> idx;
            for (int i = 1; i < p.size(); ++i) {
                const int vi = p[i].section(QLatin1Char('/'), 0, 0).toInt();
                const int resolved = (vi < 0) ? (verts.size() + vi) : (vi - 1);
                if (resolved >= 0 && resolved < verts.size()) {
                    idx.append(resolved);
                }
            }
            for (int i = 1; i + 1 < idx.size(); ++i) {
                const QVector3D &a = verts[idx[0]];
                const QVector3D &b = verts[idx[i]];
                const QVector3D &c = verts[idx[i + 1]];
                QVector3D n = QVector3D::crossProduct(b - a, c - a).normalized();
                tris.append({a, b, c, n});
            }
        }
    }
    if (tris.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("No valid triangle faces found in OBJ.");
        return false;
    }
    m_triangles = tris;
    normalizeMesh();
    update();
    return true;
}

void VExo3DViewport::normalizeMesh()
{
    if (m_triangles.isEmpty()) return;
    QVector3D mn(1e9f, 1e9f, 1e9f), mx(-1e9f, -1e9f, -1e9f);
    for (const auto &t : m_triangles) {
        for (const QVector3D &v : {t.v0, t.v1, t.v2}) {
            mn.setX(qMin(mn.x(), v.x())); mn.setY(qMin(mn.y(), v.y())); mn.setZ(qMin(mn.z(), v.z()));
            mx.setX(qMax(mx.x(), v.x())); mx.setY(qMax(mx.y(), v.y())); mx.setZ(qMax(mx.z(), v.z()));
        }
    }
    const QVector3D center = (mn + mx) * 0.5f;
    const float extent = qMax(0.001f, (mx - mn).length());
    const float scale = 2.2f / extent;
    for (auto &t : m_triangles) {
        t.v0 = (t.v0 - center) * scale;
        t.v1 = (t.v1 - center) * scale;
        t.v2 = (t.v2 - center) * scale;
    }
}

void VExo3DViewport::setLightAzimuth(float deg) { m_lightAzimuth = deg; update(); }
void VExo3DViewport::setLightElevation(float deg) { m_lightElevation = deg; update(); }
void VExo3DViewport::resetCamera() { m_yaw = 25.0f; m_pitch = 18.0f; m_distance = 3.8f; update(); }

void VExo3DViewport::initializeGL()
{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.11f, 0.12f, 0.14f, 1.0f);
}

void VExo3DViewport::resizeGL(int w, int h)
{
    glViewport(0, 0, w, qMax(1, h));
}

void VExo3DViewport::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const float aspect = float(width()) / float(qMax(1, height()));
    QMatrix4x4 proj;
    proj.perspective(42.0f, aspect, 0.1f, 100.0f);

    QMatrix4x4 view;
    view.translate(0.0f, 0.0f, -m_distance);
    view.rotate(m_pitch, 1.0f, 0.0f, 0.0f);
    view.rotate(m_yaw, 0.0f, 1.0f, 0.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(proj.constData());
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(view.constData());

    const float az = qDegreesToRadians(m_lightAzimuth);
    const float el = qDegreesToRadians(m_lightElevation);
    const QVector3D lightDir(qCos(el) * qCos(az), qSin(el), qCos(el) * qSin(az));

    glBegin(GL_TRIANGLES);
    for (const auto &t : m_triangles) {
        const float diff = qMax(0.15f, QVector3D::dotProduct(t.normal, lightDir.normalized()));
        glColor3f(0.78f * diff, 0.82f * diff, 0.90f * diff);
        glVertex3f(t.v0.x(), t.v0.y(), t.v0.z());
        glVertex3f(t.v1.x(), t.v1.y(), t.v1.z());
        glVertex3f(t.v2.x(), t.v2.y(), t.v2.z());
    }
    glEnd();
}

void VExo3DViewport::mousePressEvent(QMouseEvent *event) { m_lastMouse = event->pos(); }

void VExo3DViewport::mouseMoveEvent(QMouseEvent *event)
{
    const QPoint d = event->pos() - m_lastMouse;
    m_lastMouse = event->pos();
    if (event->buttons() & Qt::LeftButton) {
        m_yaw += d.x() * 0.6f;
        m_pitch = qBound(-85.0f, m_pitch + d.y() * 0.6f, 85.0f);
        update();
    }
}

void VExo3DViewport::wheelEvent(QWheelEvent *event)
{
    m_distance = qBound(1.2f, m_distance - event->angleDelta().y() * 0.002f, 15.0f);
    update();
}

QImage VExo3DViewport::renderToImage(bool extractLinesAndTones)
{
    QImage src = grabFramebuffer().convertToFormat(QImage::Format_ARGB32);
    if (!extractLinesAndTones) {
        return src;
    }
    // Sobel edge + halftone screentone LT Conversion
    QImage out(src.size(), QImage::Format_ARGB32);
    out.fill(Qt::transparent);
    const int w = src.width(), h = src.height();
    for (int y = 1; y < h - 1; ++y) {
        for (int x = 1; x < w - 1; ++x) {
            auto lum = [&](int px, int py) {
                return qGray(src.pixel(px, py));
            };
            const int gx = -lum(x-1,y-1) + lum(x+1,y-1) - 2*lum(x-1,y) + 2*lum(x+1,y) - lum(x-1,y+1) + lum(x+1,y+1);
            const int gy = -lum(x-1,y-1) - 2*lum(x,y-1) - lum(x+1,y-1) + lum(x-1,y+1) + 2*lum(x,y+1) + lum(x+1,y+1);
            const int mag = qMin(255, int(qSqrt(double(gx*gx + gy*gy))));
            if (mag > 42) {
                out.setPixel(x, y, qRgba(12, 12, 16, 255));
            } else {
                const int g = lum(x, y);
                // Halftone dot pattern for shadow regions
                if (g > 32 && g < 130 && ((x % 4 == 0) && (y % 4 == 0))) {
                    out.setPixel(x, y, qRgba(24, 24, 30, 180));
                }
            }
        }
    }
    return out;
}

VExo3DStudioDock::VExo3DStudioDock()
    : QDockWidget(i18n("VExoPaint 3D Studio"))
{
    auto *container = new QWidget(this);
    auto *layout = new QVBoxLayout(container);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(6);

    m_viewport = new VExo3DViewport(container);
    layout->addWidget(m_viewport, 1);

    auto *rowPresets = new QHBoxLayout();
    auto *btnMannequin = new QPushButton(i18n("Mannequin"), container);
    auto *btnHead = new QPushButton(i18n("Head"), container);
    auto *btnImport = new QPushButton(i18n("Import OBJ..."), container);
    rowPresets->addWidget(btnMannequin);
    rowPresets->addWidget(btnHead);
    rowPresets->addWidget(btnImport);
    layout->addLayout(rowPresets);

    auto *sliderLight = new QSlider(Qt::Horizontal, container);
    sliderLight->setRange(0, 360);
    sliderLight->setValue(45);
    layout->addWidget(new QLabel(i18n("Light Direction:"), container));
    layout->addWidget(sliderLight);

    auto *rowRender = new QHBoxLayout();
    auto *btnProject = new QPushButton(i18n("Render to Layer"), container);
    auto *btnLT = new QPushButton(i18n("LT Convert (Lines & Tones)"), container);
    rowRender->addWidget(btnProject);
    rowRender->addWidget(btnLT);
    layout->addLayout(rowRender);

    connect(btnMannequin, &QPushButton::clicked, m_viewport, &VExo3DViewport::loadProceduralMannequin);
    connect(btnHead, &QPushButton::clicked, m_viewport, &VExo3DViewport::loadProceduralHead);
    connect(btnImport, &QPushButton::clicked, this, &VExo3DStudioDock::onImportObj);
    connect(sliderLight, &QSlider::valueChanged, this, [this](int v) { m_viewport->setLightAzimuth(float(v)); });
    connect(btnProject, &QPushButton::clicked, this, [this]() { onProjectToLayer(false); });
    connect(btnLT, &QPushButton::clicked, this, [this]() { onProjectToLayer(true); });

    setWidget(container);
}

void VExo3DStudioDock::setCanvas(KoCanvasBase *) {}
void VExo3DStudioDock::setViewManager(KisViewManager *kisview) { m_viewManager = kisview; }

void VExo3DStudioDock::onImportObj()
{
    const QString path = QFileDialog::getOpenFileName(this, i18n("Import 3D Model (OBJ)"), QString(), i18n("Wavefront OBJ (*.obj)"));
    if (path.isEmpty()) return;
    QString err;
    if (!m_viewport->loadObjFile(path, &err)) {
        QMessageBox::warning(this, i18n("VExoPaint 3D Import"), err);
    }
}

void VExo3DStudioDock::onProjectToLayer(bool ltConversion)
{
    if (!m_viewManager || !m_viewManager->image()) {
        QMessageBox::information(this, i18n("VExoPaint 3D Studio"), i18n("Open a document first to project 3D onto a layer."));
        return;
    }
    KisImageSP img = m_viewManager->image();
    QImage rendered = m_viewport->renderToImage(ltConversion);
    if (rendered.isNull()) return;

    KisPaintLayerSP layer = new KisPaintLayer(img, ltConversion ? i18n("3D LT Lines & Tones") : i18n("3D Reference Render"), OPACITY_OPAQUE_U8);
    layer->paintDevice()->convertFromQImage(rendered, nullptr);
    img->addNode(layer, img->rootLayer());
    img->refreshGraphAsync();
}
