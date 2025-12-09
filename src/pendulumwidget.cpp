#include "pendulumwidget.h"

#include <QPaintEvent>
#include <QPainter>
#include <QtMath>

PendulumWidget::PendulumWidget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Pendulum Simulator");
    setMinimumSize(400, 400);

    connect(&m_timer, &QTimer::timeout, this, &PendulumWidget::advanceSimulation);
    m_timer.start(static_cast<int>(m_timeStep * 1000.0));
}

void PendulumWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(245, 245, 245));

    const QPointF pivot(width() / 2.0, height() / 4.0);
    const QPointF bob(
        pivot.x() + m_lengthPixels * qSin(m_angle),
        pivot.y() + m_lengthPixels * qCos(m_angle)
    );

    painter.setPen(QPen(Qt::black, 3.0));
    painter.drawLine(pivot, bob);

    painter.setBrush(Qt::darkGray);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(pivot, 6, 6);

    painter.setBrush(QColor(200, 50, 50));
    painter.drawEllipse(bob, 14, 14);
}

void PendulumWidget::advanceSimulation()
{
    stepSimulation();
    update();
}

void PendulumWidget::stepSimulation()
{
    // Simple Euler integration for angular motion of a pendulum.
    const double angularAcceleration = - (m_gravity / m_lengthMeters) * qSin(m_angle);

    m_angularVelocity += angularAcceleration * m_timeStep;
    m_angularVelocity *= (1.0 - m_damping * m_timeStep); // introduce light damping
    m_angle += m_angularVelocity * m_timeStep;
}
