/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExoComicDock.h"

#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QImage>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QVBoxLayout>
#include <klocalizedstring.h>

#include <KisViewManager.h>
#include <kis_image.h>
#include <kis_group_layer.h>
#include <kis_paint_device.h>
#include <kis_paint_layer.h>

VExoComicDock::VExoComicDock()
    : QDockWidget(i18n("VExoPaint Manga & Webtoon"))
{
    auto *container = new QWidget(this);
    auto *layout = new QVBoxLayout(container);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(8);

    // Panel Grid Generator
    auto *grpPanels = new QGroupBox(i18n("Manga Panels & Gutters"), container);
    auto *pf = new QFormLayout(grpPanels);
    m_spinRows = new QSpinBox(grpPanels);
    m_spinRows->setRange(1, 10);
    m_spinRows->setValue(3);
    m_spinCols = new QSpinBox(grpPanels);
    m_spinCols->setRange(1, 6);
    m_spinCols->setValue(2);
    m_spinGutter = new QSpinBox(grpPanels);
    m_spinGutter->setRange(4, 120);
    m_spinGutter->setValue(28);
    auto *btnPanels = new QPushButton(i18n("Generate Panel Borders Layer"), grpPanels);
    pf->addRow(i18n("Rows:"), m_spinRows);
    pf->addRow(i18n("Columns:"), m_spinCols);
    pf->addRow(i18n("Gutter (px):"), m_spinGutter);
    pf->addRow(btnPanels);
    layout->addWidget(grpPanels);

    // Balloons & Screentones
    auto *grpAssets = new QGroupBox(i18n("Comic Elements"), container);
    auto *al = new QVBoxLayout(grpAssets);
    auto *btnBalloon = new QPushButton(i18n("Add Speech Balloon Layer"), grpAssets);
    auto *btnTone = new QPushButton(i18n("Add 60-LPI Screentone Layer"), grpAssets);
    al->addWidget(btnBalloon);
    al->addWidget(btnTone);
    layout->addWidget(grpAssets);

    // Webtoon Auto-Slicer
    auto *grpWebtoon = new QGroupBox(i18n("Webtoon Vertical Export"), container);
    auto *wf = new QFormLayout(grpWebtoon);
    m_spinSliceHeight = new QSpinBox(grpWebtoon);
    m_spinSliceHeight->setRange(400, 4096);
    m_spinSliceHeight->setValue(1280);
    auto *btnSlice = new QPushButton(i18n("Auto-Slice & Export PNGs..."), grpWebtoon);
    wf->addRow(i18n("Slice Height (px):"), m_spinSliceHeight);
    wf->addRow(btnSlice);
    layout->addWidget(grpWebtoon);

    layout->addStretch(1);

    connect(btnPanels, &QPushButton::clicked, this, &VExoComicDock::onCreatePanelGrid);
    connect(btnBalloon, &QPushButton::clicked, this, &VExoComicDock::onInsertSpeechBalloon);
    connect(btnTone, &QPushButton::clicked, this, &VExoComicDock::onGenerateScreentone);
    connect(btnSlice, &QPushButton::clicked, this, &VExoComicDock::onExportWebtoonSlices);

    setWidget(container);
}

void VExoComicDock::setCanvas(KoCanvasBase *) {}
void VExoComicDock::setViewManager(KisViewManager *kisview) { m_viewManager = kisview; }

void VExoComicDock::onCreatePanelGrid()
{
    if (!m_viewManager || !m_viewManager->image()) return;
    KisImageSP img = m_viewManager->image();
    const int w = img->width();
    const int h = img->height();
    const int rows = m_spinRows->value();
    const int cols = m_spinCols->value();
    const int gutter = m_spinGutter->value();
    const int margin = qMax(gutter, qMin(w, h) / 20);

    QImage canvas(w, h, QImage::Format_ARGB32);
    canvas.fill(Qt::transparent);
    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(Qt::black, qMax(3, qMin(w, h) / 350)));
    p.setBrush(Qt::NoBrush);

    const double cellW = double(w - 2 * margin - (cols - 1) * gutter) / cols;
    const double cellH = double(h - 2 * margin - (rows - 1) * gutter) / rows;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const double x = margin + c * (cellW + gutter);
            const double y = margin + r * (cellH + gutter);
            p.drawRect(QRectF(x, y, cellW, cellH));
        }
    }
    p.end();

    KisPaintLayerSP layer = new KisPaintLayer(img, i18n("Manga Panels (%1x%2)", rows, cols), OPACITY_OPAQUE_U8);
    layer->paintDevice()->convertFromQImage(canvas, nullptr);
    img->addNode(layer, img->rootLayer());
    img->refreshGraphAsync();
}

void VExoComicDock::onInsertSpeechBalloon()
{
    if (!m_viewManager || !m_viewManager->image()) return;
    KisImageSP img = m_viewManager->image();
    const int w = img->width();
    const int h = img->height();

    QImage canvas(w, h, QImage::Format_ARGB32);
    canvas.fill(Qt::transparent);
    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing, true);

    const double bw = w * 0.28;
    const double bh = h * 0.16;
    const double cx = w * 0.5;
    const double cy = h * 0.35;

    QPainterPath path;
    path.addEllipse(QRectF(cx - bw * 0.5, cy - bh * 0.5, bw, bh));
    QPainterPath tail;
    tail.moveTo(cx - bw * 0.12, cy + bh * 0.42);
    tail.lineTo(cx - bw * 0.26, cy + bh * 0.85);
    tail.lineTo(cx + bw * 0.04, cy + bh * 0.46);
    tail.closeSubpath();
    path = path.united(tail);

    p.setBrush(Qt::white);
    p.setPen(QPen(Qt::black, qMax(3, qMin(w, h) / 380)));
    p.drawPath(path);
    p.end();

    KisPaintLayerSP layer = new KisPaintLayer(img, i18n("Speech Balloon"), OPACITY_OPAQUE_U8);
    layer->paintDevice()->convertFromQImage(canvas, nullptr);
    img->addNode(layer, img->rootLayer());
    img->refreshGraphAsync();
}

void VExoComicDock::onGenerateScreentone()
{
    if (!m_viewManager || !m_viewManager->image()) return;
    KisImageSP img = m_viewManager->image();
    const int w = img->width();
    const int h = img->height();

    QImage canvas(w, h, QImage::Format_ARGB32);
    canvas.fill(Qt::transparent);
    QPainter p(&canvas);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 140));
    const int step = 8;
    for (int y = 0; y < h; y += step) {
        const int xOffset = ((y / step) % 2) * (step / 2);
        for (int x = xOffset; x < w; x += step) {
            p.drawEllipse(QPointF(x, y), 1.6, 1.6);
        }
    }
    p.end();

    KisPaintLayerSP layer = new KisPaintLayer(img, i18n("Manga Screentone"), OPACITY_OPAQUE_U8);
    layer->paintDevice()->convertFromQImage(canvas, nullptr);
    img->addNode(layer, img->rootLayer());
    img->refreshGraphAsync();
}

void VExoComicDock::onExportWebtoonSlices()
{
    if (!m_viewManager || !m_viewManager->image()) return;
    const QString outDir = QFileDialog::getExistingDirectory(this, i18n("Select Webtoon Export Folder"));
    if (outDir.isEmpty()) return;

    KisImageSP img = m_viewManager->image();
    QImage full = img->convertToQImage(img->bounds(), nullptr);
    const int sliceH = m_spinSliceHeight->value();
    int idx = 1;
    for (int y = 0; y < full.height(); y += sliceH) {
        const int curH = qMin(sliceH, full.height() - y);
        QImage slice = full.copy(0, y, full.width(), curH);
        const QString file = QDir(outDir).filePath(QString::asprintf("webtoon_slice_%03d.png", idx++));
        slice.save(file, "PNG");
    }
    QMessageBox::information(this, i18n("Webtoon Export Complete"),
                             i18n("Exported %1 vertical slices to %2.", idx - 1, outDir));
}
