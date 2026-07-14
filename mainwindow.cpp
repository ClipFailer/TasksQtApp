#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>
#include <QTextStream>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Tasks");

    QString path = QCoreApplication::applicationDirPath() + "/tasks.txt";

    QFile file(path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);

        while(!in.atEnd())
        {
            QString taskText = in.readLine().trimmed();
            if (!taskText.isEmpty())
                ui->taskList->addItem(taskText);
        }
    }

    file.close();

    auto addTask = [this]()
    {
        QString taskText = ui->taskInput->text().trimmed();

        if (taskText.isEmpty()) return;

        ui->taskList->addItem(taskText);
        ui->taskInput->clear();
    };

    connect(ui->addBtn, &QPushButton::clicked, addTask);
    connect(ui->taskInput, &QLineEdit::returnPressed, addTask);

    connect(ui->removeTask, &QPushButton::clicked, [this]() {
        QListWidgetItem* item = ui->taskList->currentItem();

        if (!item) return;

        delete ui->taskList->takeItem(ui->taskList->row(item));
    });
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QString path = QCoreApplication::applicationDirPath() + "/tasks.txt";

    QFile file(path);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);

        for (int i = 0; i < ui->taskList->count(); ++i)
        {
            out << ui->taskList->item(i)->text() + "\n";
        }

        file.close();
    }

    event->accept();
}

MainWindow::~MainWindow()
{
    delete ui;
}
