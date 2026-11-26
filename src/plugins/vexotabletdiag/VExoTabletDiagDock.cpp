/*
 * SPDX-FileCopyrightText: 2026 VExoPaint Project
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "VExoTabletDiagDock.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QTabletEvent>
#include <QVBoxLayout>
#include <klocalizedstring.h>

static QString pointerTypeToString(QTabletEvent::PointerType pt)
{
    switch (pt) {
    case QTabletEvent::Pen: return QStringLiteral("Stylus (Pen)");
    case QTabletEvent::Eraser: return QStringLiteral("Eraser");
    case QTabletEvent::Cursor: return QStringLiteral("Cursor / Puck");
    default: return QStringLiteral("Unknown");
    }
}

VExoTabletCanvasPad::VExoTabletCanvasPad(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(140);
    setMouseTracking(true);
    setAttribute(Qt::WA_TabletTracking, true);
}

void VExoTabletCanvasPad::clearHistory()
{
    m_samples.clear();
    update();
}

void VExoTabletCanvasPad::tabletEvent(QTabletEvent *event)
{
    // Real OS/driver pressure only (never simulated).
    const double pressure = event->pressure();
    const QPointF pos = event->posF();
    const bool down = (event->type() == QEvent::TabletPress ||
                       (event->type() == QEvent::TabletMove && pressure > 0.0));
    if (down) {
        if (m_samples.size() > 2000) {
            m_samples.remove(0, 500);
        }
        m_samples.append({pos, pressure, true});
        update();
    }

    Q_EMIT telemetryUpdated(
        QStringLiteral("Tablet (WinTab/WinInk)"),
        pos.x(), pos.y(),
        pressure,
        event->xTilt(), event->yTilt(),
        event->rotation(),
        pointerTypeToString(event->pointerType()),
        event->buttons(),
        true);

    event->accept();
}

void VExoTabletCanvasPad::mousePressEvent(QMouseEvent *event)
{
    // Mouse has no pressure sensor: report 0.0 honestly.
    m_samples.append({event->localPos(), 0.0, false});
    update();
    Q_EMIT telemetryUpdated(
        QStringLiteral("Mouse (No Pressure Sensor)"),
        event->localPos().x(), event->localPos().y(),
        0.0, 0, 0, 0.0,
        QStringLiteral("Mouse"),
        event->buttons(),
        false);
}

void VExoTabletCanvasPad::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() != Qt::NoButton) {
        if (m_samples.size() > 2000) {
            m_samples.remove(0, 500);
        }
        m_samples.append({event->localPos(), 0.0, false});
        update();
    }
    Q_EMIT telemetryUpdated(
        QStringLiteral("Mouse (No Pressure Sensor)"),
        event->localPos().x(), event->localPos().y(),
        0.0, 0, 0, 0.0,
        QStringLiteral("Mouse"),
        event->buttons(),
        false);
}

void VExoTabletCanvasPad::mouseReleaseEvent(QMouseEvent *event)
{
    Q_EMIT telemetryUpdated(
        QStringLiteral("Mouse (No Pressure Sensor)"),
        event->localPos().x(), event->localPos().y(),
        0.0, 0, 0, 0.0,
        QStringLiteral("Mouse"),
        event->buttons(),
        false);
}

void VExoTabletCanvasPad::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.fillRect(rect(), QColor(26, 27, 30));
    p.setPen(QPen(QColor(60, 66, 78), 1));
    p.drawRect(rect().adjusted(0, 0, -1, -1));

    if (m_samples.isEmpty()) {
        p.setPen(QColor(150, 158, 172));
        p.drawText(rect(), Qt::AlignCenter,
                   i18n("Draw here with stylus or mouse to inspect live raw events"));
        return;
    }

    for (const Sample &s : m_samples) {
        const double radius = s.isTablet ? (1.5 + s.pressure * 10.0) : 2.0;
        const QColor col = s.isTablet ? QColor(76, 139, 245) : QColor(120, 130, 145);
        p.setPen(Qt::NoPen);
        p.setBrush(col);
        p.drawEllipse(s.pos, radius, radius);
    }
}

VExoTabletDiagDock::VExoTabletDiagDock()
    : QDockWidget(i18n("VExoPaint Tablet Diagnostics"))
{
    auto *container = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(container);
    mainLayout->setContentsMargins(6, 6, 6, 6);
    mainLayout->setSpacing(6);

    auto *form = new QFormLayout();
    m_lblSource = new QLabel(QStringLiteral("Waiting for input..."));
    m_lblCoords = new QLabel(QStringLiteral("0.0, 0.0"));
    m_lblPressure = new QLabel(QStringLiteral("0.0000 (N/A)"));
    m_lblTilt = new QLabel(QStringLiteral("X: 0°  Y: 0°"));
    m_lblRotation = new QLabel(QStringLiteral("0.0°"));
    m_lblPointer = new QLabel(QStringLiteral("None"));
    m_lblButtons = new QLabel(QStringLiteral("0x0"));

    m_pressureBar = new QProgressBar();
    m_pressureBar->setRange(0, 10000);
    m_pressureBar->setValue(0);
    m_pressureBar->setTextVisible(false);
    m_pressureBar->setFixedHeight(10);

    form->addRow(i18n("Source:"), m_lblSource);
    form->addRow(i18n("Coords:"), m_lblCoords);
    form->addRow(i18n("Pressure:"), m_lblPressure);
    form->addRow(i18n("Level:"), m_pressureBar);
    form->addRow(i18n("Tilt:"), m_lblTilt);
    form->addRow(i18n("Rotation:"), m_lblRotation);
    form->addRow(i18n("Pointer:"), m_lblPointer);
    form->addRow(i18n("Buttons:"), m_lblButtons);
    mainLayout->addLayout(form);

    m_pad = new VExoTabletCanvasPad(container);
    mainLayout->addWidget(m_pad);

    m_log = new QPlainTextEdit(container);
    m_log->setReadOnly(true);
    m_log->setMaximumBlockCount(100);
    m_log->setFixedHeight(90);
    mainLayout->addWidget(m_log);

    auto *btnClear = new QPushButton(i18n("Clear Diagnostics"), container);
    mainLayout->addWidget(btnClear);

    connect(m_pad, &VExoTabletCanvasPad::telemetryUpdated,
            this, &VExoTabletDiagDock::onTelemetry);
    connect(btnClear, &QPushButton::clicked,
            this, &VExoTabletDiagDock::clearDiagnostics);

    setWidget(container);
}

void VExoTabletDiagDock::setCanvas(KoCanvasBase *) {}
void VExoTabletDiagDock::setViewManager(KisViewManager *) {}

void VExoTabletDiagDock::onTelemetry(const QString &source,
                                     double x, double y,
                                     double pressure,
                                     int xTilt, int yTilt,
                                     double rotation,
                                     const QString &pointerType,
                                     Qt::MouseButtons buttons,
                                     bool inProximity)
{
    m_lblSource->setText(source);
    m_lblCoords->setText(QString::asprintf("%.2f, %.2f", x, y));
    m_lblPressure->setText(inProximity
                           ? QString::asprintf("%.4f (%.1f%%)", pressure, pressure * 100.0)
                           : QStringLiteral("0.0000 (No Stylus)"));
    m_pressureBar->setValue(inProximity ? qBound(0, int(pressure * 10000.0), 10000) : 0);
    m_lblTilt->setText(QString::asprintf("X: %d°  Y: %d°", xTilt, yTilt));
    m_lblRotation->setText(QString::asprintf("%.2f°", rotation));
    m_lblPointer->setText(pointerType);
    m_lblButtons->setText(QString::asprintf("0x%X", unsigned(buttons)));

    if ((++m_eventCount % 15) == 0) {
        m_log->appendPlainText(
            QString::asprintf("[%s] (%.1f,%.1f) P=%.4f Tilt=(%d,%d) Rot=%.1f",
                              qPrintable(pointerType), x, y, pressure, xTilt, yTilt, rotation));
    }
}

void VExoTabletDiagDock::clearDiagnostics()
{
    m_pad->clearHistory();
    m_log->clear();
    m_eventCount = 0;
}
