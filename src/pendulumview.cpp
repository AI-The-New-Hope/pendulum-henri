#include "pendulumview.h"

#include <QPaintEvent>
#include <QPainter>
#include <QtMath>

namespace
{
constexpr double kMinLength = 0.1;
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
}

void PendulumView::setDamping(double damping)
{
    m_damping = qMax(0.0, damping);
}

void PendulumView::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(245, 245, 245));

    const double lengthPixels = m_lengthMeters * m_pixelsPerMeter;
    const QPointF pivot(width() / 2.0, height() / 5.0);
    const QPointF bob(
        pivot.x() + lengthPixels * qSin(m_angle),
        pivot.y() + lengthPixels * qCos(m_angle)
    );

    painter.setPen(QPen(Qt::black, 3.0));
    painter.drawLine(pivot, bob);

    painter.setBrush(Qt::darkGray);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(pivot, 6, 6);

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
    const double angularAcceleration = -(m_gravity / m_lengthMeters) * qSin(m_angle);

    m_angularVelocity += angularAcceleration * m_timeStep;
    m_angularVelocity *= (1.0 - m_damping * m_timeStep);
    m_angle += m_angularVelocity * m_timeStep;
}
