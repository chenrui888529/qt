#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QIcon>
#include <QPixmap>
#include <QPalette>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <time.h>
#include <QDebug>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_mode(ORDER_MODE), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("音乐播放器");

    m_player = new QMediaPlayer(this);
    setFixedSize(1020, 720);
    initButtons();
    setBackGround(":/image/backGround1.png");
    m_player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.9); // 设置音量
    QString musicPath = "file:///root/tmp/music/Justin Timberlake - Five Hundred Miles.mp3";
    m_player->setSource(QUrl::fromLocalFile(musicPath));
    m_musicDir = "file:///root/tmp/music";
    QUrl dirUrl(m_musicDir);
    QString localDirPath = dirUrl.toLocalFile();
    loadAppointMusicDir(localDirPath);
    srand(time(NULL));
}
void MainWindow::setButtonStyle(QPushButton *button, const QString &filename)
{
    button->setFixedSize(50, 50);
    button->setIcon(QIcon(filename));
    button->setIconSize(QSize(ui->prevbtn->width(), ui->prevbtn->height()));
    button->setStyleSheet("background-color:transparent");
}

void MainWindow::initButtons()
{
    setButtonStyle(ui->prevbtn, ":/icon/prev.svg");
    setButtonStyle(ui->playbrn, ":/icon/play.svg");
    setButtonStyle(ui->nextbtn, ":/icon/next.svg");
    setButtonStyle(ui->modebtn, ":/icon/order.svg");
    setButtonStyle(ui->listbtn, ":/icon/music.svg");

    connect(ui->playbrn, &QPushButton::clicked, this, &MainWindow::handleplaySlot);
    connect(ui->modebtn, &QPushButton::clicked, this, &MainWindow::handleModeSlot);
    connect(ui->nextbtn, &QPushButton::clicked, this, &MainWindow::handlenextSlot);
    connect(ui->prevbtn, &QPushButton::clicked, this, &MainWindow::handleprevSlot);
}
void MainWindow::startPlayMusic()
{
    if (!ui->musicList->currentItem()) {
        return; // 如果没有当前项，直接返回
    }
    QString musicName = ui->musicList->currentItem()->text();
    QString musicAbsPath = m_musicDir + "/" + musicName + ".mp3";
    m_player->setSource(QUrl(musicAbsPath));
    m_player->play();
    ui->playbrn->setIcon(QIcon(":/icon/stop.svg"));
}
void MainWindow::handleprevSlot()
{
    int currentRow = ui->musicList->currentRow();

    int prevRow = 0;
    if (m_mode == ORDER_MODE) {
        prevRow = currentRow - 1;
        if (prevRow < 0) { prevRow = ui->musicList->count() - 1; }
    } else if (m_mode == RANDOM_MODE) {
        int cnt = 0;
        do {
            prevRow = rand() % ui->musicList->count();
        } while ((currentRow == prevRow) && (cnt <= 3));
    }

    else if (m_mode == CIRCLE_MODE) {
        prevRow = currentRow;
    }
    ui->musicList->setCurrentRow(prevRow);
    startPlayMusic();
}

void MainWindow::handlenextSlot()
{
    int currentRow = ui->musicList->currentRow();

    int nextRow = 0;
    if (m_mode == ORDER_MODE) {
        nextRow = (currentRow + 1) % ui->musicList->count();
    } else if (m_mode == RANDOM_MODE) {
        int cnt = 0;
        do {
            nextRow = rand() % ui->musicList->count();
            cnt++;
        } while ((currentRow == nextRow) && (cnt <= 3));
    }

    else if (m_mode == CIRCLE_MODE) {
        nextRow = currentRow;
    }
    ui->musicList->setCurrentRow(nextRow);
    startPlayMusic();
}
void MainWindow::handleModeSlot()
{
    if (m_mode == ORDER_MODE) {
        m_mode = RANDOM_MODE;
        ui->modebtn->setIcon(QIcon(":/icon/random.svg"));
    } else if (m_mode == RANDOM_MODE) {
        m_mode = CIRCLE_MODE;
        ui->modebtn->setIcon(QIcon(":/icon/circle.svg"));
    } else if (m_mode == CIRCLE_MODE)

    {
        m_mode = ORDER_MODE;
        ui->modebtn->setIcon(QIcon(":/icon/order.svg"));
    }
}

void MainWindow::handleplaySlot()
{
    if (m_player->playbackState() == QMediaPlayer::PlayingState) {
        m_player->pause();
        ui->playbrn->setIcon(QIcon(":/icon/play.svg"));
    } else {
        m_player->play();
        ui->playbrn->setIcon(QIcon(":/icon/stop.svg"));
    }
}
void MainWindow::setBackGround(const QString &filename)
{
    QPixmap pixmap(filename);
    QSize windowSize = this->size();
    QPixmap scalePixmap = pixmap.scaled(windowSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QPalette palette = this->palette();
    palette.setBrush(QPalette::Window, QBrush(scalePixmap));
    this->setPalette(palette);
}

void MainWindow::loadAppointMusicDir(const QString &filepath)
{
    QDir dir(filepath);
    if (dir.exists() == false) {
        QMessageBox::warning(this, "文件夹", "文件夹打开失败");
        return;
    }
    QFileInfoList fileList = dir.entryInfoList(QDir::Files);

    for (auto element : fileList) {
        if (element.suffix() == "mp3") { ui->musicList->addItem(element.baseName()); }
    }
    ui->musicList->setCurrentRow(0);
}
MainWindow::~MainWindow()
{
    delete ui;
}
