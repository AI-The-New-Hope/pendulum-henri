#pragma once

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

class QElapsedTimer;

class PendulumView : public QWidget
{
    Q_OBJECT

public:
    explicit PendulumView(QWidget *parent = nullptr);

    void setLengthMeters(double length);
    void setDamping(double damping);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void advanceSimulation();

private:
    void stepSimulation();
    QPointF pivot() const;
    QPointF bobPosition() const;
    double lengthInPixels() const;

    QTimer m_timer;
    double m_angle = 0.6;
    double m_angularVelocity = 0.0;
    double m_lengthMeters = 1.0;
    double m_damping = 0.02;

    const double m_gravity = 9.81;
    const double m_timeStep = 1.0 / 60.0;
    const double m_pixelsPerMeter = 180.0;

    bool m_dragging = false;
    double m_lastDragAngle = 0.0;
    double m_lastDragTime = 0.0;
    double m_dragAngularVelocity = 0.0;
    QElapsedTimer m_dragTimer;
};
