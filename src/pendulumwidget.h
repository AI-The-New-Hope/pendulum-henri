#pragma once

#include <QWidget>

class QLabel;
class QSlider;
class PendulumView;

class PendulumWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PendulumWidget(QWidget *parent = nullptr);

private slots:
    void handleLengthChanged(int value);
    void handleDampingChanged(int value);

private:
    void updateLengthLabel(double meters);
    void updateDampingLabel(double damping);

    PendulumView *m_view = nullptr;
    QSlider *m_lengthSlider = nullptr;
    QSlider *m_dampingSlider = nullptr;
    QLabel *m_lengthLabel = nullptr;
    QLabel *m_dampingLabel = nullptr;
};
