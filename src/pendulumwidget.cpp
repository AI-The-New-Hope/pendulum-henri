#include "pendulumwidget.h"

#include "pendulumview.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSlider>
#include <QString>
#include <QVBoxLayout>

namespace
{
constexpr int kLengthMinCm = 50;
constexpr int kLengthMaxCm = 200;
constexpr int kDampingMin = 0;
constexpr int kDampingMax = 100;
constexpr double kLengthScale = 0.01;   // centimeters to meters
constexpr double kDampingScale = 0.001; // slider units to damping factor
}

PendulumWidget::PendulumWidget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Pendulum Simulator");

    m_view = new PendulumView(this);

    m_lengthSlider = new QSlider(Qt::Horizontal, this);
    m_lengthSlider->setRange(kLengthMinCm, kLengthMaxCm);
    m_lengthSlider->setValue(100);
    m_lengthSlider->setTickPosition(QSlider::TicksBelow);

    m_dampingSlider = new QSlider(Qt::Horizontal, this);
    m_dampingSlider->setRange(kDampingMin, kDampingMax);
    m_dampingSlider->setValue(static_cast<int>(0.02 / kDampingScale));
    m_dampingSlider->setTickPosition(QSlider::TicksBelow);

    m_lengthLabel = new QLabel(this);
    m_dampingLabel = new QLabel(this);

    auto *formLayout = new QFormLayout;
    formLayout->addRow("Length", m_lengthSlider);
    formLayout->addRow(QString(), m_lengthLabel);
    formLayout->addRow("Damping", m_dampingSlider);
    formLayout->addRow(QString(), m_dampingLabel);

    auto *controlsGroup = new QGroupBox("Simulation Controls", this);
    controlsGroup->setLayout(formLayout);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_view, 1);
    layout->addWidget(controlsGroup);
    setLayout(layout);

    connect(m_lengthSlider, &QSlider::valueChanged, this, &PendulumWidget::handleLengthChanged);
    connect(m_dampingSlider, &QSlider::valueChanged, this, &PendulumWidget::handleDampingChanged);

    handleLengthChanged(m_lengthSlider->value());
    handleDampingChanged(m_dampingSlider->value());
}

void PendulumWidget::handleLengthChanged(int value)
{
    const double lengthMeters = value * kLengthScale;
    m_view->setLengthMeters(lengthMeters);
    updateLengthLabel(lengthMeters);
}

void PendulumWidget::handleDampingChanged(int value)
{
    const double damping = value * kDampingScale;
    m_view->setDamping(damping);
    updateDampingLabel(damping);
}

void PendulumWidget::updateLengthLabel(double meters)
{
    m_lengthLabel->setText(QStringLiteral("Current: %1 m").arg(meters, 0, 'f', 2));
}

void PendulumWidget::updateDampingLabel(double damping)
{
    m_dampingLabel->setText(QStringLiteral("Current: %1").arg(damping, 0, 'f', 3));
}
