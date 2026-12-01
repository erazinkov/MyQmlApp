#ifndef DATACONCATENATORWORKER_H
#define DATACONCATENATORWORKER_H

#include <QObject>
#include <QTimer>
#include <QFileInfo>
#include <QFile>
#include <QDateTime>
#include <QCryptographicHash>

class DataConcatenatorWorker : public QObject
{
    Q_OBJECT
public:
    explicit DataConcatenatorWorker(const QString &sourcePath,
                                    const QString &targetPath,
                                    int pollIntervalMs = 2000,
                                    QObject *parent = nullptr);

signals:
    void binaryAppended(qint64 bytesAppended, const QByteArray &sha256);
    void errorOccurred(const QString &error);

public slots:
    void dataBinaryAppend(bool isDataBinaryAppend);

private slots:
    void pollFile();

private:
    bool m_isDataBinaryAppend = false;
    QString m_sourcePath;
    QString m_targetPath;
    QTimer m_timer{this};

    QDateTime m_lastCommittedMod;
    qint64 m_lastCommittedSize = -1;
    qint64 m_minimumSize = 1024 * 1024;
    QByteArray m_lastCommittedHash;

    bool m_pendingWrite = false;
    QDateTime m_pendingMod;
    qint64 m_pendingSize = -1;
    bool m_initialTargetPath = false;


    QByteArray computeFileHash(const QString &path);
    bool appendBinaryWithRollback();
};

#endif // DATACONCATENATORWORKER_H
