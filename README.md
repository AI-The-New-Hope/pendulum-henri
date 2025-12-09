# pendulum

A simple pendulum simulation that allows you to simulate a pendulum adjusting the length and dampening. The pendulum can be grabbed and thrown with the mouse.

## Dependencies

Since this program was written with c++ using the qt libraries, the following packages need to be installed (Debian):

build-essential (contains gcc, g++ and make)
cmake
qtbase5-dev or qt6-base-dev (the library for the gui)

## Compilation

To compile this code run:

mkdir build
cmake -S . -B build && cmake --build build

## Running the code

To run this code use:
./build/pendulum

## Codex prompts to generate this code

╭───────────────────────────────────────────╮
│ >_ OpenAI Codex (v0.0.0)                  │
│                                           │
│ model:     gpt-5-codex   /model to change │
│ directory: ~/projects/pendulum            │
╰───────────────────────────────────────────╯

  To get started, describe a task or try one of these commands:

  /init - create an AGENTS.md file with instructions for Codex
  /status - show current session configuration
  /approvals - choose what Codex can do without approval
  /model - choose what model and reasoning effort to use
  /review - review any changes and find issues


› Please write a c++ program to simulate the movement of a pendulum. Use a
  subfolder src for the source files. Additionally I want you to use qt to
  visualize the pendulum.


────────────────────────────────────────────────────────────────────────────────

• Pendulum App

  - CMake project now targets Qt 5/6, builds the pendulum executable, and
  enables automoc/autouic for Qt widgets; see CMakeLists.txt:1.
  - PendulumWidget advances a simple physics model each timer tick and
  repaints the pendulum bob and rod; see src/pendulumwidget.h:1 and src/
  pendulumwidget.cpp:1.
  - Application entry point launches QApplication and displays the widget; see
  src/main.cpp:1.

  Build & run:

  1. cmake -S . -B build && cmake --build build
  2. ./build/pendulum

  I couldn’t run the build here, so you may want to verify those commands
  locally.


› I just installed cmake for you. Please try again.


────────────────────────────────────────────────────────────────────────────────

• Build succeeded—cmake --build build produced the pendulum executable at build/
  pendulum. You can launch it with ./build/pendulum to see the Qt visualization.


› This is great. Please add sliders to change the length of the pendulum and
  dampening during the simulation.


────────────────────────────────────────────────────────────────────────────────

• - Introduced PendulumView to own the simulation loop and drawing logic while
  exposing setters for pendulum length and damping; see src/pendulumview.h:1 and
  src/pendulumview.cpp:1.
  - Reworked PendulumWidget into a composite widget with a dedicated canvas
  plus Qt sliders and labels that update the simulation in real time; see src/
  pendulumwidget.h:1 and src/pendulumwidget.cpp:1.
  - Updated the build to compile the new view class; see CMakeLists.txt:1.

  Build already verified with cmake --build build. Next, run ./build/pendulum to
  try the adjustable controls.


› Add the possibility to grab the weight of pendulum and accelerate it by
  dragging it with the mouse. The anchor point should remain fixed.


• Edited src/pendulumview.h (+8 -0)
     5
     6 +class QElapsedTimer;
     7 +
     8  class PendulumView : public QWidget
       ⋮
    35      const double m_pixelsPerMeter = 180.0;
    36 +
    37 +    bool m_dragging = false;
    38 +    double m_lastDragAngle = 0.0;
    39 +    double m_lastDragTime = 0.0;
    40 +    double m_dragAngularVelocity = 0.0;
    41 +    QElapsedTimer *m_dragTimer = nullptr;
    42  };

• Edited src/pendulumview.h (+2 -1)
     2
     3 +#include <QElapsedTimer>
     4  #include <QTimer>
       ⋮
    41      double m_dragAngularVelocity = 0.0;
    41 -    QElapsedTimer *m_dragTimer = nullptr;
    42 +    QElapsedTimer m_dragTimer;
    43  };

• Edited src/pendulumview.h (+6 -0)
    20      void paintEvent(QPaintEvent *event) override;
    21 +    void mousePressEvent(QMouseEvent *event) override;
    22 +    void mouseMoveEvent(QMouseEvent *event) override;
    23 +    void mouseReleaseEvent(QMouseEvent *event) override;
    24
       ⋮
    29      void stepSimulation();
    30 +    QPointF pivot() const;
    31 +    QPointF bobPosition() const;
    32 +    double lengthPixels() const;
    33

• Edited src/pendulumview.cpp (+101 -6)
      2
      3 +#include <QCursor>
      4 +#include <QMouseEvent>
      5  #include <QPaintEvent>
        ⋮
     11  constexpr double kMinLength = 0.1;
     12 +constexpr double kDragCaptureRadius = 22.0;
     13  }
        ⋮
     26      m_lengthMeters = qMax(length, kMinLength);
     27 +    update();
     28  }
        ⋮
     32      m_damping = qMax(0.0, damping);
     33 +    update();
     34  }
        ⋮
     43
     39 -    const double lengthPixels = m_lengthMeters * m_pixelsPerMeter;
     40 -    const QPointF pivot(width() / 2.0, height() / 5.0);
     44 +    const double lengthPixels = lengthPixels();
     45 +    const QPointF pivotPoint = pivot();
     46      const QPointF bob(
     42 -        pivot.x() + lengthPixels * qSin(m_angle),
     43 -        pivot.y() + lengthPixels * qCos(m_angle)
     47 +        pivotPoint.x() + lengthPixels * qSin(m_angle),
     48 +        pivotPoint.y() + lengthPixels * qCos(m_angle)
     49      );
        ⋮
     51      painter.setPen(QPen(Qt::black, 3.0));
     47 -    painter.drawLine(pivot, bob);
     52 +    painter.drawLine(pivotPoint, bob);
     53
        ⋮
     55      painter.setPen(Qt::NoPen);
     51 -    painter.drawEllipse(pivot, 6, 6);
     56 +    painter.drawEllipse(pivotPoint, 6, 6);
     57
        ⋮
     69  {
     70 +    if (m_dragging) {
     71 +        return;
     72 +    }
     73 +
     74      const double angularAcceleration = -(m_gravity / m_lengthMeters) *
         qSin(m_angle);
        ⋮
     79  }
     80 +
     81 +QPointF PendulumView::pivot() const
     82 +{
     83 +    return QPointF(width() / 2.0, height() / 5.0);
     84 +}
     85 +
     86 +QPointF PendulumView::bobPosition() const
     87 +{
     88 +    const double lengthPx = lengthPixels();
     89 +    const QPointF pivotPoint = pivot();
     90 +    return QPointF(
     91 +        pivotPoint.x() + lengthPx * qSin(m_angle),
     92 +        pivotPoint.y() + lengthPx * qCos(m_angle)
     93 +    );
     94 +}
     95 +
     96 +double PendulumView::lengthPixels() const
     97 +{
     98 +    return m_lengthMeters * m_pixelsPerMeter;
     99 +}
    100 +
    101 +void PendulumView::mousePressEvent(QMouseEvent *event)
    102 +{
    103 +    const QPointF pos = event->pos();
    104 +    const QPointF bobPos = bobPosition();
    105 +    const double distance = QLineF(pos, bobPos).length();
    106 +
    107 +    if (distance <= kDragCaptureRadius) {
    108 +        m_dragging = true;
    109 +        m_timer.stop();
    110 +        m_dragTimer.start();
    111 +        m_lastDragTime = 0.0;
    112 +        m_lastDragAngle = m_angle;
    113 +        m_dragAngularVelocity = 0.0;
    114 +        m_angularVelocity = 0.0;
    115 +        setCursor(Qt::ClosedHandCursor);
    116 +        event->accept();
    117 +        return;
    118 +    }
    119 +
    120 +    QWidget::mousePressEvent(event);
    121 +}
    122 +
    123 +void PendulumView::mouseMoveEvent(QMouseEvent *event)
    124 +{
    125 +    if (!m_dragging) {
    126 +        QWidget::mouseMoveEvent(event);
    127 +        return;
    128 +    }
    129 +
    130 +    const QPointF pivotPoint = pivot();
    131 +    QPointF delta = event->pos() - pivotPoint;
    132 +    if (QLineF(QPointF(0, 0), delta).length() < 1e-3) {
    133 +        event->accept();
    134 +        return;
    135 +    }
    136 +
    137 +    const double angle = qAtan2(delta.x(), delta.y());
    138 +    m_angle = angle;
    139 +
    140 +    const double elapsedSec = static_cast<double>(m_dragTimer.elapsed()
         ) / 1000.0;
    141 +    const double dt = elapsedSec - m_lastDragTime;
    142 +    if (dt > 0.0) {
    143 +        const double angleDelta = qAtan2(qSin(angle - m_lastDragAngle),
          qCos(angle - m_lastDragAngle));
    144 +        m_dragAngularVelocity = angleDelta / dt;
    145 +        m_lastDragAngle = angle;
    146 +        m_lastDragTime = elapsedSec;
    147 +    }
    148 +
    149 +    update();
    150 +    event->accept();
    151 +}
    152 +
    153 +void PendulumView::mouseReleaseEvent(QMouseEvent *event)
    154 +{
    155 +    if (!m_dragging) {
    156 +        QWidget::mouseReleaseEvent(event);
    157 +        return;
    158 +    }
    159 +
    160 +    m_dragging = false;
    161 +    m_angularVelocity = m_dragAngularVelocity;
    162 +    setCursor(Qt::ArrowCursor);
    163 +    m_timer.start(static_cast<int>(m_timeStep * 1000.0));
    164 +    event->accept();
    165 +}

• Edited src/pendulumview.cpp (+1 -0)
    3  #include <QCursor>
    4 +#include <QLineF>
    5  #include <QMouseEvent>

• Ran cmake --build build
  └ /home/henri/projects/pendulum/src/pendulumview.cpp: In member function
    ‘virtual void PendulumView::paintEvent(QPaintEvent*)’:
    /home/henri/projects/pendulum/src/pendulumview.cpp:45:45: error:
    ‘lengthPixels’ cannot be used as a function
    … +3 lines
    gmake[1]: *** [CMakeFiles/Makefile2:86: CMakeFiles/pendulum.dir/all] Error 2
    gmake: *** [Makefile:91: all] Error 2

• Edited src/pendulumview.h (+1 -1)
    31      QPointF bobPosition() const;
    32 -    double lengthPixels() const;
    32 +    double lengthInPixels() const;
    33

• Edited src/pendulumview.cpp (+3 -3)
    44
    45 -    const double lengthPixels = lengthPixels();
    45 +    const double lengthPixels = lengthInPixels();
    46      const QPointF pivotPoint = pivot();
       ⋮
    88  {
    89 -    const double lengthPx = lengthPixels();
    89 +    const double lengthPx = lengthInPixels();
    90      const QPointF pivotPoint = pivot();
       ⋮
    96
    97 -double PendulumView::lengthPixels() const
    97 +double PendulumView::lengthInPixels() const
    98  {

• Ran cmake --build build
  └ [  0%] Built target pendulum_autogen_timestamp_deps
    [ 14%] Automatic MOC and UIC for target pendulum
    … +4 lines
    [ 71%] Linking CXX executable pendulum
    [100%] Built target pendulum

• Explored
  └ Read pendulumview.cpp

─ Worked for 1m 42s ────────────────────────────────────────────────────────────

• Interactive Drag

  - PendulumView now overrides mouse press/move/release to let you grab the bob,
    constrain it around the fixed pivot, and impart velocity based on your drag
    speed; see src/pendulumview.cpp:37 and src/pendulumview.cpp:102.
  - While dragging, the integrator pauses and resumes once you
    release, preserving slider-configured length and damping; see src/
    pendulumview.cpp:69.
  - Slider setters trigger immediate repaints so the view reflects length/
    damping tweaks even mid-drag; see src/pendulumview.cpp:25.

  Build is already green (cmake --build build). Next run ./build/pendulum to try
  the grab-and-throw interaction.
