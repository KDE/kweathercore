/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include "reply.h"

class QNetworkAccessManager;
namespace KWeatherCore
{
class GeoTimezonePrivate;
/*!
 * \class KWeatherCore::GeoTimezone
 * \inmodule KWeatherCore
 * \brief The GeoTimezone class is used to obtain a timezone via coordinates.
 *
 * This is a class to obtain a timezone via coordinates.
 * It emits Reply::finished when the \l timezone result is available.
 */
class KWEATHERCORE_EXPORT GeoTimezone : public Reply
{
    Q_OBJECT
public:
    /*!
     * Creates a GeoTimezone with network access manager \a nam,
     * the \a latitude and \a longitude of the request location,
     * and parent \a parent.
     */
    GeoTimezone(QNetworkAccessManager *nam, double latitude, double longitude, QObject *parent = nullptr);

    /*!
     * Returns the result IANA timezone string.
     */
    QString timezone() const;

private:
    Q_DECLARE_PRIVATE(GeoTimezone)
};
}
