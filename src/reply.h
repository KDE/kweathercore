/*
 * SPDX-FileCopyrightText: 2022 Volker Krause <vkrause@kde.org>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef KWEATHERCORE_REPLY_H
#define KWEATHERCORE_REPLY_H

#include <kweathercore/kweathercore_export.h>

#include <QObject>

#include <memory>

namespace KWeatherCore
{

class ReplyPrivate;

/*!
 * \class KWeatherCore::Reply
 * \inmodule KWeatherCore
 * \brief The Reply class is the base class for all asynchronous jobs.
 *
 * This class is the bae for all asynchronous jobs.
 * \since 0.6
 */
class KWEATHERCORE_EXPORT Reply : public QObject
{
    Q_OBJECT
public:
    ~Reply() override;

    /*!
     * \enum KWeatherCore::Reply::Error
     * Possible error states of the job.
     * \value NoError
     *        There was no error.
     * \value NetworkError
     *        Network operation failed
     * \value RateLimitExceeded
     *        Remote API rate limited exceeded
     * \value NotFound
     *        The queried information could not be found by the backend (e.g. unknown location).
     * \value NoService
     *        There is no service available for obtaining the requested information.
     */
    enum Error {
        NoError,
        NetworkError,
        RateLimitExceeded,
        NotFound,
        NoService,
    };

    /*!
     * Returns the error state of the job.
     */
    Error error() const;

    /*!
     * Returns the error message of the job.
     * Only valid if \l error returns something other than \c NoError.
     */
    QString errorMessage() const;

Q_SIGNALS:
    /*!
     * Emitted once the job has been finished, either successfully or with an error.
     *
     * Connect to this signal for every job you create to obtain its result and
     * delete it eventually.
     */
    void finished();

protected:
    explicit Reply(ReplyPrivate *dd, QObject *parent);

    Q_DECLARE_PRIVATE(Reply)
    std::unique_ptr<ReplyPrivate> d_ptr;
};

}

#endif // KWEATHERCORE_REPLY_H
