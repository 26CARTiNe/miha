#pragma once

#include <QString>
#include <vector>

class Code {
public:
    Code(int height, int width);
    Code();
    std::vector<std::vector<QChar>> getKey() const;
    QString getAlphabet() const;

    void setKey();
    void setScale(int height, int width);

    void clearEncryptedStr();
    void clearDecryptedStr();

    QString encrypt(const QString& str);
    QString decrypt(QString str);


private:
    int height_;
    int width_;
    const QString ABC_ = QString::fromStdString("_АБВГДЕЖЗИКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ");
    std::vector<std::vector<QChar>> key_;
};
