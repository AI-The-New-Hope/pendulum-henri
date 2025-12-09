#pragma once

#include <QTimer>
#include <QWidget>

class PendulumWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PendulumWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void advanceSimulation();

private:
    void stepSimulation();

    QTimer m_timer;
    double m_angle = 0.6;             // initial angle in radians
    double m_angularVelocity = 0.0;   // angular velocity in rad/s
    const double m_lengthMeters = 1.0;
    const double m_gravity = 9.81;
    const double m_damping = 0.02;    // simple proportional damping
    const double m_timeStep = 1.0 / 60.0;
    const double m_lengthPixels = 180.0;
};
