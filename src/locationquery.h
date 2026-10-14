/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include "locationqueryresult.h"
#include <QObject>
#include <kweathercore/kweathercore_export.h>
#include <memory>

class QNetworkAccessManager;

namespace KWeatherCore
{
class LocationQueryReply;
class LocationQueryPrivate;
/*!
 * \class KWeatherCore::LocationQuery
 * \inmodule KWeatherCore
 * \brief The LocationQuery class locates the current location and searches locations by name.
 *
 * This is a class that locates the current location (GPS or IP) and searches
 * locations by name.
 *
 * Example usage:
 * \code
 * #include <KWeatherCore/LocationQuery>
 * using namespace KWeatherCore;
 *
 *   //...
 *
 * LocationQuery m_locationSource;
 *
 * // find places called "Oslo"
 * auto reply = m_locationSource.query("Oslo");
 * connect(reply, &LocationQueryReply::finished, [reply]()
 *          {
 *              reply->deleteLater();
 *              if (reply->error() != LocationQueryReply::NoError) {
 *                  qDebug() << "can't find this place";
 *                  return;
 *              }
 *              for(auto location : reply->result())
 *              {
 *                  qDebug() << location.toponymName();
 *              }
 *          });
 *
 * auto reply = m_locationSource.locate();
 * connect(reply, &LocationQuery::finsihed, []() {
 *    reply->deleteLater();
 *    if (reply->error() == LocationQueryReply::NoError)
 *      qDebug() << "your coordinate: " << reply->result.first().latitude() << ", " << reply->result().first().replylongitude();
 * }
 * //...
 * \endcode
 */
class KWEATHERCORE_EXPORT LocationQuery : public QObject
{
    Q_OBJECT
public:
    /*!
     * Creates a LocationQuery with parent \a parent.
     */
    explicit LocationQuery(QObject *parent = nullptr);
    ~LocationQuery() override;
    /*!
     * Returns the result of querying locations by name.
     * \a name is the name of the location, not necessarily in English.
     * \a number is the maximum number of queries returned, the actual number
     * of queries returned may be less than this.
     */
    LocationQueryReply *query(const QString &name, int number = 30);
    /*!
     * Returns the current location.
     */
    LocationQueryReply *locate();

    /*!
     * Sets the network access manager to use for network operations to \a nam.
     * If not set, an instance is created internally.
     * Ownership is not transferred.
     */
    void setNetworkAccessManager(QNetworkAccessManager *nam);

private:
    std::unique_ptr<LocationQueryPrivate> d;
};
}
