#include "../include/Code.hpp"

#include <QString>
#include <QDebug>

Code::Code(int height, int width) : height_(height), width_(width) { }

Code::Code() : height_(0), width_(0) {}

std::vector<std::vector<QChar>> Code::getKey() const {
    return key_;
}

QString Code::getAlphabet() const {
    return ABC_;
}

void Code::setKey() {
    key_ = std::vector<std::vector<QChar>>(height_, std::vector<QChar>(width_));

    for (int i = 0; i < height_; ++i) {
        for (int j = 0; j < width_; ++j) {
            key_[i][j] = ABC_[i * width_ + j];
        }
    }
}

void Code::setScale(int height, int width) {
    height_ = height;
    width_ = width;
}

QString Code::encrypt(const QString& str) {
    QString result = str;

    for (int i = 0; i < result.length(); i += 2) {
        QChar fst = result[i];
        QChar snd = result[i + 1];

        if (fst == snd) {
            result.insert(i + 1, "_");
        }
    }

    if (result.length() % 2) {
        result.append("_");
    }

    for (int i = 0; i < result.length(); i += 2) {
        int fst = ABC_.indexOf(result[i]);
        int snd = ABC_.indexOf(result[i + 1]);

        if (fst / width_ == snd / width_) {
            if (!((fst + 1) % width_)) {
                result[i] = ABC_[fst - width_ + 1];
            } else {
                result[i] = ABC_[fst + 1];
            }

            if (!((snd + 1) % width_)) {
                result[i + 1] = ABC_[snd - width_ + 1];
            } else {
                result[i + 1] = ABC_[snd + 1];
            }
        } else if (fst % width_ == snd % width_) {
            if (static_cast<int>(fst + width_) >= height_ * width_) {
                result[i] = ABC_[fst % width_];
            } else {
                result[i] = ABC_[fst + width_];
            }

            if (static_cast<int>(snd + width_) >= height_ * width_) {
                result[i + 1] = ABC_[snd % width_];
            } else {
                result[i + 1] = ABC_[snd + width_];
            }
        } else {
            result[i] = ABC_[snd / width_ * width_ + fst % width_];
            result[i + 1] = ABC_[fst / width_ * width_ + snd % width_];
        }
    }

    return result;
}

QString Code::decrypt(QString str) {
    if (str.length() % 2) {
        str.append("_");
    }

    QString result = str;
    str.clear();
    for (int i = 0; i < result.length(); i += 2) {
        int fst = ABC_.indexOf(result[i]);
        int snd = ABC_.indexOf(result[i + 1]);

        if (fst / width_ == snd / width_) {
            if (!(fst % width_)) {
                result[i] = ABC_[fst + width_ - 1];
            } else {
                result[i] = ABC_[fst - 1];
            }

            if (!(snd % width_)) {
                result[i + 1] = ABC_[snd + width_ - 1];
            } else {
                result[i + 1] = ABC_[snd - 1];
            }
        } else if (fst % width_ == snd % width_) {
            if (static_cast<int>(fst - width_) < 0) {
                result[i] = ABC_[width_ * (height_ - 1) + fst % width_];
            } else {
                result[i] = ABC_[fst - width_];
            }

            if (static_cast<int>(snd - width_) < 0) {
                result[i + 1] = ABC_[width_ * (height_ - 1) + snd % width_];
            } else {
                result[i + 1] = ABC_[snd - width_];
            }
        } else {
            result[i] = ABC_[snd / width_ * width_ + fst % width_];
            result[i + 1] = ABC_[fst / width_ * width_ + snd % width_];
        }
    }

    if (!(result.length() % 2) && (result[result.length() - 1] == '_')) {
        result.remove(result.length() - 1, 1);
    }

    str += result[0];
    for (int i = 1; i < result.length(); ++i) {
        if (result[i] == '_' && result[i - 1] == result[i + 1] && i % 2) {
            continue;
        }
        str += result[i];
    }

    return str;
}
