#pragma once

#include "../include/Code.hpp"
#include <QLabel>
#include <QPushButton>
#include <QInputDialog>
#include <QKeyEvent>
#include <QMainWindow>
#include <QTextEdit>
#include <QStackedLayout>
#include <qboxlayout.h>
#include <qmessagebox.h>
#include <qvalidator.h>
#include <stack>

class QStackedLayout;
class QTextEdit;
class QTableWidget;
class QMenu;
class QAction;
class QStatusBar;
class QGroupBox;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onCreateFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onExit();

    void onWrongCrypt();

    void onEncryptPolygrammic();

    void onDecryptPolygrammic();

    void onAbout();
    void onHelp();

    void onTextChanged();

private:
    class CustomTextEdit : public QTextEdit {
    public:
        CustomTextEdit(QWidget* parent) : QTextEdit(parent) {}
    protected:
        void keyPressEvent(QKeyEvent* event) override {
            if (event->key() == Qt::Key_Backspace) {
                QTextEdit::keyPressEvent(event);
                return;
            }
            if (event->text().contains(QRegExp("[^А-ИК-Я_\b]")) || toPlainText().size() >= 30) {
                return;
            }

            QTextEdit::keyPressEvent(event);
        }
    };


    Code* code_ = nullptr;

    void setupCentralWidget();
    void initKeyDialog();
    void setupMenuBar();
    void updateMenuState();

    void showError(const QString& message);
    void showWarning(const QString& message);
    void showInfo(const QString& message);

    bool showKeyDialog(int& height, int& width);
    
    std::stack<QString> m_line_;

    CustomTextEdit* line_edit_;

    QMenu* m_fileMenu_;
    QMenu* m_encryptMenu_;
    QMenu* m_decryptMenu_;
    QMenu* m_helpMenu_;

    QAction* m_createAction_;
    QAction* m_openAction_;
    QAction* m_saveAction_;
    QAction* m_saveAsAction_;
    QAction* m_exitAction_;

    QAction* m_encryptMonoalphabetAction_;
    QAction* m_encryptHomophonicAction_;
    QAction* m_encryptPolyalphabetAction_;
    QAction* m_encryptPolygrammicAction_;

    QAction* m_decryptMonoalphabetAction_;
    QAction* m_decryptHomophonicAction_;
    QAction* m_decryptPolyalphabetAction_;
    QAction* m_decryptPolygrammicAction_;

    QAction* m_aboutAction_;
    QAction* m_helpAction_;

    QStackedLayout* mainLayout_;

    QInputDialog* key_dialog_;
    QMessageBox* wrong_key_;
    QMessageBox* help_;

    bool is_opened_;
    QString filename_;
};
