#include "base_window.h"
#include "ui_base_window.h"

#include <QFileDialog>
#include <QStyle>

BaseWindow::BaseWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::BaseWindow)
{
}

BaseWindow::~BaseWindow()
{
    delete ui;
}

BaseWindow *BaseWindow::init()
{
    if (m_initialized) {
        return this;
    }
    m_initialized = true;

    ui->setupUi(this);
    setWindowTitle(tr("Base Window"));

    connect(ui->saveButton, &QPushButton::clicked, this, [this] {
        emit saveRequested(ui->lastNameEdit->text(), ui->firstNameEdit->text(),
                           ui->middleNameEdit->text(), ui->emailEdit->text(), filePath());
    });
    connect(ui->loadButton, &QPushButton::clicked, this, [this] {
        emit loadRequested(filePath());
    });
    connect(ui->updateButton, &QPushButton::clicked, this, [this] {
        emit updateRequested(ui->lastNameEdit->text(), ui->firstNameEdit->text(),
                             ui->middleNameEdit->text(), ui->emailEdit->text(), filePath());
    });
    connect(ui->deleteButton, &QPushButton::clicked, this, [this] {
        emit deleteRequested(filePath());
    });
    connect(ui->browseButton, &QPushButton::clicked, this, &BaseWindow::browseForFile);

    return this;
}

// The "state" property lets a style sheet color the status:
// QLabel#statusLabel[state="error"] { ... }
static void setStatusState(QWidget *label, const char *state)
{
    label->setProperty("state", state);
    label->style()->unpolish(label);
    label->style()->polish(label);
}

void BaseWindow::setStatusText(const QString &text)
{
    setStatusState(ui->statusLabel, "ok");
    ui->statusLabel->setText(text);
}

QString BaseWindow::statusText() const
{
    return ui->statusLabel->text();
}

void BaseWindow::setFilePath(const QString &filePath)
{
    ui->filePathEdit->setText(filePath);
}

QString BaseWindow::filePath() const
{
    return ui->filePathEdit->text();
}

void BaseWindow::showPerson(const QString &lastName, const QString &firstName,
                            const QString &middleName, const QString &email)
{
    ui->lastNameEdit->setText(lastName);
    ui->firstNameEdit->setText(firstName);
    ui->middleNameEdit->setText(middleName);
    ui->emailEdit->setText(email);
    setStatusText(tr("Загружено из %1").arg(filePath()));
}

void BaseWindow::showSaved(const QString &filePath)
{
    setStatusText(tr("Сохранено в %1").arg(filePath));
}

void BaseWindow::showUpdated(const QString &filePath)
{
    setStatusText(tr("Изменено в %1").arg(filePath));
}

void BaseWindow::showDeleted(const QString &filePath)
{
    ui->lastNameEdit->clear();
    ui->firstNameEdit->clear();
    ui->middleNameEdit->clear();
    ui->emailEdit->clear();
    setStatusText(tr("Удалено: %1").arg(filePath));
}

void BaseWindow::showError(const QString &error)
{
    setStatusState(ui->statusLabel, "error");
    ui->statusLabel->setText(tr("Ошибка: %1").arg(error));
}

void BaseWindow::browseForFile()
{
    const QString path = QFileDialog::getSaveFileName(this, tr("Куда сохранить"), filePath(),
                                                      tr("JSON (*.json)"));
    if (!path.isEmpty())
        setFilePath(path);
}
