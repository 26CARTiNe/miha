#include "../include/MainWindow.hpp"

#include <QProcess>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QLineEdit>
#include <QTableWidget>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QHeaderView>
#include <QDialog>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QDebug>
#include <qabstractbutton.h>
#include <qapplication.h>
#include <qglobal.h>
#include <qinputdialog.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qregularexpression.h>
#include <qvalidator.h>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , mainLayout_(nullptr)
    , line_edit_(nullptr)
    , is_opened_(false)
    , code_(nullptr)
    , key_dialog_(nullptr)
    , m_line_(std::stack<QString>()) {

    setupCentralWidget();
    setupMenuBar();

    updateMenuState();

    resize(800, 600);
    setWindowTitle("Шифрование методами подстановки");
}

MainWindow::~MainWindow() {}

void MainWindow::setupCentralWidget() {
    QWidget* centralWidget = new QWidget(this);

    mainLayout_ = new QStackedLayout(centralWidget);
    line_edit_ = new CustomTextEdit(centralWidget);
    mainLayout_->addWidget(line_edit_);

    initKeyDialog();

    line_edit_->setEnabled(false);
    line_edit_->setVisible(true);
    connect(line_edit_, &QTextEdit::textChanged, this, &MainWindow::onTextChanged);

    mainLayout_->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    setCentralWidget(centralWidget);
}

void MainWindow::initKeyDialog() {
    key_dialog_ = new QInputDialog(this);
    key_dialog_->setWindowFlag(Qt::WindowStaysOnTopHint);
    key_dialog_->setWindowTitle("Ключ");
    key_dialog_->setLabelText("");
    key_dialog_->setInputMode(QInputDialog::TextInput);
    key_dialog_->setOkButtonText("OK");
    key_dialog_->setCancelButtonText("ESC");

    connect(key_dialog_, &QInputDialog::accepted, this, [&]() {
        int height, width;
        if (!showKeyDialog(height, width)) {
            key_dialog_->show();
            key_dialog_->setTextValue("");
            QMessageBox* wrong_message = new QMessageBox(this);
            wrong_message->setModal(true);
            wrong_message->setAttribute(Qt::WA_DeleteOnClose);
            wrong_message->setWindowTitle("");
            wrong_message->setInformativeText("Значение ключа неправильное");
            wrong_message->show();
            wrong_message->setIcon(QMessageBox::Critical);
            return;
        }
    });
}

void MainWindow::setupMenuBar() {
    m_createAction_ = new QAction("Создать", this);
    connect(m_createAction_, &QAction::triggered, this, &MainWindow::onCreateFile);

    m_openAction_ = new QAction("Открыть", this);
    connect(m_openAction_, &QAction::triggered, this, &MainWindow::onOpenFile);

    m_saveAction_ = new QAction("Сохранить", this);
    m_saveAction_->setEnabled(false);
    connect(m_saveAction_, &QAction::triggered, this, &MainWindow::onSaveFile);

    m_saveAsAction_ = new QAction("Сохранить как", this);
    m_saveAsAction_->setEnabled(true);
    connect(m_saveAsAction_, &QAction::triggered, this, &MainWindow::onSaveAsFile);

    m_exitAction_ = new QAction("Выход", this);
    connect(m_exitAction_, &QAction::triggered, this, &MainWindow::onExit);

    // Encrypt method

    m_encryptMonoalphabetAction_ = new QAction("Моноалфавитная", this);
    m_encryptMonoalphabetAction_->setEnabled(true);
    connect(m_encryptMonoalphabetAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_encryptHomophonicAction_ = new QAction("Гомофоническая", this);
    m_encryptHomophonicAction_->setEnabled(true);
    connect(m_encryptHomophonicAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_encryptPolyalphabetAction_ = new QAction("Полиалфавитная", this);
    m_encryptPolyalphabetAction_->setEnabled(true);
    connect(m_encryptPolyalphabetAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_encryptPolygrammicAction_ = new QAction("Полиграммная", this);
    m_encryptPolygrammicAction_->setEnabled(true);
    connect(m_encryptPolygrammicAction_, &QAction::triggered, this, &MainWindow::onEncryptPolygrammic);

    // Decrypt method

    m_decryptMonoalphabetAction_ = new QAction("Моноалфавитная", this);
    m_decryptMonoalphabetAction_->setEnabled(true);
    connect(m_decryptMonoalphabetAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_decryptHomophonicAction_ = new QAction("Гомофоническая", this);
    m_decryptHomophonicAction_->setEnabled(true);
    connect(m_decryptHomophonicAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_decryptPolyalphabetAction_ = new QAction("Полиалфавитная", this);
    m_decryptPolyalphabetAction_->setEnabled(true);
    connect(m_decryptPolyalphabetAction_, &QAction::triggered, this, &MainWindow::onWrongCrypt);

    m_decryptPolygrammicAction_ = new QAction("Полиграммная", this);
    m_decryptPolygrammicAction_->setEnabled(true);
    connect(m_decryptPolygrammicAction_, &QAction::triggered, this, &MainWindow::onDecryptPolygrammic);

    m_aboutAction_ = new QAction("О программе", this);
    connect(m_aboutAction_, &QAction::triggered, this, &MainWindow::onAbout);

    m_helpAction_ = new QAction("Помощь", this);
    m_helpAction_->setEnabled(false);
    connect(m_helpAction_, &QAction::triggered, this, &MainWindow::onHelp);

    m_fileMenu_ = menuBar()->addMenu("Файл");
    m_fileMenu_->addAction(m_createAction_);
    m_fileMenu_->addAction(m_openAction_);
    m_fileMenu_->addSeparator();
    m_fileMenu_->addAction(m_saveAction_);
    m_fileMenu_->addAction(m_saveAsAction_);
    m_fileMenu_->addSeparator();
    m_fileMenu_->addAction(m_exitAction_);

    m_encryptMenu_ = menuBar()->addMenu("Зашифровать");
    m_encryptMenu_->setEnabled(false);
    m_encryptMenu_->addAction(m_encryptMonoalphabetAction_);
    m_encryptMenu_->addAction(m_encryptHomophonicAction_);
    m_encryptMenu_->addAction(m_encryptPolyalphabetAction_);
    m_encryptMenu_->addAction(m_encryptPolygrammicAction_);

    m_decryptMenu_ = menuBar()->addMenu("Расшифровать");
    m_decryptMenu_->setEnabled(false);
    m_decryptMenu_->addAction(m_decryptMonoalphabetAction_);
    m_decryptMenu_->addAction(m_decryptHomophonicAction_);
    m_decryptMenu_->addAction(m_decryptPolyalphabetAction_);
    m_decryptMenu_->addAction(m_decryptPolygrammicAction_);

    m_helpMenu_ = menuBar()->addMenu("Справка");
    m_helpMenu_->addAction(m_aboutAction_);
    m_helpMenu_->addAction(m_helpAction_);

    m_exitAction_ = menuBar()->addAction(QObject::tr("Выход"));
    connect(m_exitAction_, &QAction::triggered, this, &MainWindow::onExit);
}

void MainWindow::updateMenuState() {
    bool hasText = !line_edit_->toPlainText().isEmpty();
    m_encryptMenu_->setEnabled(hasText);
    m_decryptMenu_->setEnabled(hasText);
    m_saveAction_->setEnabled(is_opened_);
    m_helpAction_->setEnabled(!line_edit_->toPlainText().isEmpty());
}

void MainWindow::showError(const QString& message) {
    QMessageBox::critical(this, "Ошибка", message);
}

void MainWindow::showWarning(const QString& message) {
    QMessageBox::warning(this, "Предупреждение", message);
}

void MainWindow::showInfo(const QString& message) {
    QMessageBox::information(this, "Информация", message);
}

bool MainWindow::showKeyDialog(int& height, int& width) {
    key_dialog_->show();

    QString key = key_dialog_->textValue();
    if(!key.isEmpty()) {
        if (key == "2 16") {
            height = 2;
            width = 16;
            key_dialog_->hide();
            return true;
        } else if (key == "4 8") {
            height = 4;
            width = 8;
            key_dialog_->hide();
            return true;
        } else if (key == "8 4") {
            height = 8;
            width = 4;
            key_dialog_->hide();
            return true;
        }  else if (key == "16 2") {
            height = 16;
            width = 2;
            key_dialog_->hide();
            return true;
        }
    }

    return false;
}

void MainWindow::onCreateFile() {
    if (code_) {
        delete code_;
        code_ = nullptr;
    }
    code_ = new Code;

    while (!m_line_.empty()) {
        m_line_.pop();
    }
    line_edit_->clear();

    m_line_.push("");
    line_edit_->insertPlainText(m_line_.top());

    is_opened_ = false;
    line_edit_->setEnabled(true);
    line_edit_->setReadOnly(false);
    line_edit_->setFocus();

    updateMenuState();
}

void MainWindow::onOpenFile() {
    filename_ = QFileDialog::getOpenFileName(this,
                                            "Открыть файл",
                                            QDir::homePath(),
                                            "Текстовые файлы (*.txt);;Все файлы (*)");

    if (!filename_.isEmpty()) {
        if (code_) {
            delete code_;
            code_ = nullptr;
        }

        code_ = new Code;

        if (!m_line_.empty()) {
            while (!m_line_.empty()) {
                m_line_.pop();
            }
            line_edit_->clear();
        }

        QFile file(filename_);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            in.setCodec("UTF-8");
            QString content = in.readAll().trimmed();
            m_line_.push(content);
            line_edit_->insertPlainText(m_line_.top());
            line_edit_->setEnabled(true);
            line_edit_->setReadOnly(false);
            file.close();
            is_opened_ = true;

            updateMenuState();
        } else {
            showError("Не удалось открыть файл");
        }
    }
}

void MainWindow::onSaveFile() {
    QFile file(filename_);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out.setCodec("UTF-8");
        if (m_line_.empty()) {
            out << "";
        } else if (!line_edit_->isReadOnly()) {
            out << line_edit_->toPlainText();
        } else {
            out << m_line_.top();
        }
        file.close();
    } else {
        showError("Не удалось сохранить файл");
    }
}

void MainWindow::onSaveAsFile() {
    QString filename = QFileDialog::getSaveFileName(this,
                                                    "Сохранить файл",
                                                    QDir::homePath(),
                                                    "Текстовые файлы (*.txt);;Все файлы (*)");

    if (!filename.isEmpty()) {
        QFile file(filename);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            if (m_line_.empty()) {
                out << "";
            } else if (!line_edit_->isReadOnly()) {
                out << line_edit_->toPlainText();
            } else {
                out << m_line_.top();
            }
            file.close();
            filename_ = filename;
            updateMenuState();
        } else {
            showError("Не удалось сохранить файл");
        }
    }
}

void MainWindow::onExit() {
    close();
}

void MainWindow::onWrongCrypt() {
    QMessageBox msgBox(this);
    msgBox.setText("Указанный метод не реализован");
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.button(QMessageBox::Ok)->hide();
    msgBox.setWindowFlags(
        msgBox.windowFlags() & ~Qt::WindowContextHelpButtonHint
    );
    msgBox.setWindowTitle(" ");
    msgBox.exec();
}

void MainWindow::onEncryptPolygrammic() {
    int height, width;
    if (!showKeyDialog(height, width)) {
        return;
    }

    if (m_line_.size() == 1) {
        m_line_.push(line_edit_->toPlainText());
    }

    line_edit_->setReadOnly(true);

    if (!code_) {
        code_ = new Code();
    }
    code_->setScale(height, width);
    code_->setKey();

    QString encrypted = code_->encrypt(m_line_.top());
    line_edit_->insertPlainText("\n" + encrypted);
    m_line_.push(encrypted);

    key_dialog_->show();

    updateMenuState();
}

void MainWindow::onDecryptPolygrammic() {
    int height, width;
    if (!showKeyDialog(height, width)) {
        return;
    }

    if (m_line_.size() == 1) {
        m_line_.push(line_edit_->toPlainText());
    }

    line_edit_->setReadOnly(true);

    if (!code_) {
        code_ = new Code();
    }
    code_->setScale(height, width);
    code_->setKey();

    QString decrypted = code_->decrypt(m_line_.top());
    line_edit_->insertPlainText("\n" + decrypted);
    m_line_.push(decrypted);
    updateMenuState();
}

void MainWindow::onAbout() {
    showInfo("<p>Шифрование методами подстановки</p>"
            "<p>Программа предназначена для шифрования методом полиграммной замены</p>"
            "<p>Запольских Илья ИПБ-23</p>");
}

void MainWindow::onHelp() {
    QProcess::startDetached("notepad help_polygramm.txt");
}

void MainWindow::onTextChanged() {
    updateMenuState();
}
