#pragma once

#include <QMainWindow>
#include <QString>
#include <QPushButton>
#include <QMediaPlayer>
#include <QAudioOutput>

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE
enum PLAYMODE { ORDER_MODE, RANDOM_MODE, CIRCLE_MODE };

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void handleplaySlot();
    void handleModeSlot();
    void handlenextSlot();
    void handleprevSlot();

private:
    void setButtonStyle(QPushButton *button, const QString &filename);
    void initButtons();
    void setBackGround(const QString &filename);
    void loadAppointMusicDir(const QString &filepath);
    void startPlayMusic();

private:
    Ui::MainWindow *ui;

    QMediaPlayer *m_player;

    PLAYMODE m_mode;
    QString m_musicDir;
};
