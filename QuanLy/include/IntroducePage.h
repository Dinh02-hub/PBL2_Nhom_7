#ifndef INTRODUCEPAGE_H
#define INTRODUCEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QToolButton>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QTimer>

class IntroducePage : public QWidget {
    Q_OBJECT

public:
    explicit IntroducePage(QWidget *parent = nullptr);

private slots:
    void updateSlide();

private:
    QLabel *imageLabel;
    QLabel *nextImageLabel;
    QPropertyAnimation *slideAnimation;
    QLabel *backgroundLabel;
    QLabel *frontgroundLabel;
    QToolButton *crudButton;
    QToolButton *infoButton;
    QToolButton *otherButton;

    QTimer *slideTimer;
    QVector<QString> slideImages;
    int currentSlideIndex;

    QPixmap roundedPixmap(const QString &path);
    void debugResources();
};

#endif // INTRODUCEPAGE_H

