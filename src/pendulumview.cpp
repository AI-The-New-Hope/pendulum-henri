#include "pendulumview.h"

#include <QCursor>
#include <QLineF>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QtMath>

namespace
{
constexpr double kMinLength = 0.1;
constexpr double kDragCaptureRadius = 22.0;
}

PendulumView::PendulumView(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(400, 500);

    connect(&m_timer, &QTimer::timeout, this, &PendulumView::advanceSimulation);
    m_timer.start(static_cast<int>(m_timeStep * 1000.0));
}

void PendulumView::setLengthMeters(double length)
{
    m_lengthMeters = qMax(length, kMinLength);
    update();
}

void PendulumView::setDamping(double damping)
{
    m_damping = qMax(0.0, damping);
    update();
}

void PendulumView::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(245, 245, 245));

    const double lengthPixels = lengthInPixels();
    const QPointF pivotPoint = pivot();
    const QPointF bob(
        pivotPoint.x() + lengthPixels * qSin(m_angle),
        pivotPoint.y() + lengthPixels * qCos(m_angle)
    );

    painter.setPen(QPen(Qt::black, 3.0));
    painter.drawLine(pivotPoint, bob);

    painter.setBrush(Qt::darkGray);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(pivotPoint, 6, 6);

    painter.setBrush(QColor(200, 50, 50));
    painter.drawEllipse(bob, 14, 14);
}

void PendulumView::advanceSimulation()
{
    stepSimulation();
    update();
}

void PendulumView::stepSimulation()
{
    if (m_dragging) {
        return;
    }

    const double angularAcceleration = -(m_gravity / m_lengthMeters) * qSin(m_angle);

    m_angularVelocity += angularAcceleration * m_timeStep;
    m_angularVelocity *= (1.0 - m_damping * m_timeStep);
    m_angle += m_angularVelocity * m_timeStep;
}

QPointF PendulumView::pivot() const
{
    return QPointF(width() / 2.0, height() / 5.0);
}

QPointF PendulumView::bobPosition() const
{
    const double lengthPx = lengthInPixels();
    const QPointF pivotPoint = pivot();
    return QPointF(
        pivotPoint.x() + lengthPx * qSin(m_angle),
        pivotPoint.y() + lengthPx * qCos(m_angle)
    );
}

double PendulumView::lengthInPixels() const
{
    return m_lengthMeters * m_pixelsPerMeter;
}

void PendulumView::mousePressEvent(QMouseEvent *event)
{
    const QPointF pos = event->pos();
    const QPointF bobPos = bobPosition();
    const double distance = QLineF(pos, bobPos).length();

    if (distance <= kDragCaptureRadius) {
        m_dragging = true;
        m_timer.stop();
        m_dragTimer.start();
        m_lastDragTime = 0.0;
        m_lastDragAngle = m_angle;
        m_dragAngularVelocity = 0.0;
        m_angularVelocity = 0.0;
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void PendulumView::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_dragging) {
        QWidget::mouseMoveEvent(event);
        return;
    }

    const QPointF pivotPoint = pivot();
    QPointF delta = event->pos() - pivotPoint;
    if (QLineF(QPointF(0, 0), delta).length() < 1e-3) {
        event->accept();
        return;
    }

    const double angle = qAtan2(delta.x(), delta.y());
    m_angle = angle;

    const double elapsedSec = static_cast<double>(m_dragTimer.elapsed()) / 1000.0;
    const double dt = elapsedSec - m_lastDragTime;
    if (dt > 0.0) {
        const double angleDelta = qAtan2(qSin(angle - m_lastDragAngle), qCos(angle - m_lastDragAngle));
        m_dragAngularVelocity = angleDelta / dt;
        m_lastDragAngle = angle;
        m_lastDragTime = elapsedSec;
    }

    update();
    event->accept();
}

void PendulumView::mouseReleaseEvent(QMouseEvent *event)
{
    if (!m_dragging) {
        QWidget::mouseReleaseEvent(event);
        return;
    }

    m_dragging = false;
    m_angularVelocity = m_dragAngularVelocity;
    setCursor(Qt::ArrowCursor);
    m_timer.start(static_cast<int>(m_timeStep * 1000.0));
    event->accept();
}
