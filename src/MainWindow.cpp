#include "../include/MainWindow.hpp"
#include "../include/Code.hpp"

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
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qregularexpression.h>
#include <qvalidator.h>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , mainLayout_(nullptr)
     {

    is_opened_ = false;
    setupCentralWidget(false);
    setupMenuBar();

    updateMenuState();

    resize(800, 600);
    setWindowTitle("Шифрование методами подстановки");
}

MainWindow::~MainWindow() {}

void MainWindow::initValidator() {
    QRegularExpression rx("[А-И|К-Я_]{0,30}");
    regex_validator_ = new QRegularExpressionValidator(rx, this);
}

void MainWindow::setupCentralWidget(bool is_created) {
    QWidget* centralWidget = new QWidget(this);

    if (mainLayout_) {
        delete mainLayout_;
    }
    mainLayout_ = new QVBoxLayout(centralWidget);

    initValidator();

    m_line_ = std::stack<QLineEdit*>();
    initNewLine();
    m_line_.top()->setVisible(is_created);
    m_line_.top()->setValidator(regex_validator_);
    mainLayout_->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    setCentralWidget(centralWidget);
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
    m_saveAsAction_->setEnabled(false);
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
    connect(m_exitAction_, &QAction::triggered, this, &QApplication::quit);
}

void MainWindow::updateMenuState() {
    bool hasText = !m_line_.top()->text().isEmpty();
    m_encryptMenu_->setEnabled(hasText);
    m_decryptMenu_->setEnabled(hasText);
    m_helpAction_->setEnabled(hasText);
    m_saveAction_->setEnabled(is_opened_ && hasText);
    m_saveAsAction_->setEnabled(hasText);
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
    QDialog dialog(this);
    dialog.setWindowTitle("Ключ");
    dialog.setModal(true);
    dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QComboBox* sizeCombo = new QComboBox();
    sizeCombo->addItem("2 x 16");
    sizeCombo->addItem("4 x 8");
    sizeCombo->addItem("8 x 4");
    sizeCombo->addItem("16 x 2");
    sizeCombo->setCurrentIndex(1);
    layout->addWidget(sizeCombo);

    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Close);

    buttonBox->button(QDialogButtonBox::Ok)->setText("OK");
    buttonBox->button(QDialogButtonBox::Close)->setText("ESC");

    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString key = sizeCombo->currentText();
        if (key.startsWith("2")) {
            height = 2; width = 16;
        } else if (key.startsWith("4")) {
            height = 4; width = 8;
        } else if (key.startsWith("8")) {
            height = 8; width = 4;
        } else {
            height = 16; width = 2;
        }
        return true;
    }

    return false;
}

void MainWindow::initNewLine() {
    QLineEdit* new_str = new QLineEdit();
    connect(new_str, &QLineEdit::textChanged, this, &MainWindow::onTextChanged);
    mainLayout_->addWidget(new_str);
    m_line_.push(new_str);
}

void MainWindow::onCreateFile() {
    if (code_) {
        delete code_;
    }
    code_ = new Code;
    m_line_.top()->setFocus();

    is_opened_ = false;

    updateMenuState();
    setupCentralWidget(true);
}

void MainWindow::onOpenFile() {
    filename_ = QFileDialog::getOpenFileName(this,
                                            "Открыть файл",
                                            QDir::homePath(),
                                            "Текстовые файлы (*.txt);;Все файлы (*)");

    if (!filename_.isEmpty()) {
        if (code_) {
            delete code_;
        }
        code_ = new Code;

        if (!m_line_.empty()) {
            while (!m_line_.empty()) {
                delete m_line_.top();
                m_line_.pop();
            }
            initNewLine();
        }
        m_line_.top()->setVisible(true);

        QFile file(filename_);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            in.setCodec("UTF-8");
            QString content = in.readAll().trimmed();
            m_line_.top()->setText(content);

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
        out << m_line_.top()->text();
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
            out << m_line_.top()->text();
            file.close();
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

    m_line_.top()->setReadOnly(true);
    code_->setScale(height, width);
    code_->setKey();

    QString encrypted = code_->encrypt(m_line_.top()->text());
    initNewLine();
    m_line_.top()->setText(encrypted);
    m_line_.top()->setVisible(true);
    m_line_.top()->setReadOnly(true);

    updateMenuState();
}

void MainWindow::onDecryptPolygrammic() {
    int height, width;
    if (!showKeyDialog(height, width)) {
        return;
    }

    m_line_.top()->setModified(false);
    code_->setScale(height, width);
    code_->setKey();

    QString decrypted = code_->decrypt(m_line_.top()->text());
    initNewLine();
    m_line_.top()->setText(decrypted);
    m_line_.top()->setVisible(true);
    m_line_.top()->setReadOnly(true);
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "О программе",
                       "<h2>Шифрование методами подстановки</h2>"
                       "<p>Криптографические преобразования на основе подстановочных шифров методом полиграммной замены</p>"
                       "<p><b>Автор:</b> Запольских Илья</p>");
}

void MainWindow::onHelp() {
    showInfo(
        "<h3>Шифр Плейфера</h3>"
        "<p>Шифр Плейфера - это шифр полиграммной замены, основанный на прямоугольной таблице символов алфавита. Открытый текст разбивается на пары символов (биграммы).</p>"
        "<p>Правила шифрования:</p>"
        "<ol>"
        "<li>Если буквы биграммы находятся в одной строке - они заменяются символами справа (последний заменяется первым в строке).</li>"
        "<li>Если буквы находятся в одном столбце - они заменяются символами ниже (нижний заменяется первым в столбце).</li>"
        "<li>Если буквы находятся в разных строках и столбцах - они заменяются символами, образующими прямоугольник (берутся символы из той же строки, но из столбца другой буквы).</li>"
        "</ol>"
        "<p>Дополнительные правила:</p>"
        "<ul>"
        "<li>Если в биграмме встречаются одинаковые буквы, между ними вставляется символ «_».</li>"
        "<li>Если последняя буква текста остаётся без пары, к нему добавляется символ «_».</li>"
        "</ul>"
        "<p>Ключ шифра - размеры таблицы символов.</p>"
        "<p>Для алфавита из 32 букв возможны размеры: 2x16, 4x8, 8x4, 16x2.</p>"
        "<p>Расшифрование выполняется по тем же правилам, но:</p>"
        "<ul>"
        "<li>в строке - символы берутся слева,</li>"
        "<li>в столбце - символы берутся выше.</li>"
        "</ul>");
}

void MainWindow::onTextChanged(const QString& text) {
    updateMenuState();
}
