/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include "reply.h"
#include "weatherforecast.h"

class QNetworkAccessManager;

namespace KWeatherCore
{
class PendingWeatherForecastPrivate;
/*!
 * \class KWeatherCore::PendingWeatherForecast
 * \inmodule KWeatherCore
 * \brief The PendingWeatherForecast class contains the reply to an asynchronous
 * weather forecast request.
 *
 * This class contains the reply to an asynchronous weather forecast request.
 * \sa WeatherForecastSource
 */
class KWEATHERCORE_EXPORT PendingWeatherForecast : public Reply
{
    Q_OBJECT
public:
    ~PendingWeatherForecast() override;

    /*!
     * Returns a pointer to the shared weather data.
     * The pointer is nullptr until finished() is raised.
     */
    WeatherForecast value() const;

private:
    friend class WeatherForecastSource;
    explicit PendingWeatherForecast(double latitude, double longitude, const QString &timezone, QNetworkAccessManager *nam, QObject *parent = nullptr);
    explicit PendingWeatherForecast(WeatherForecast data, QObject *parent = nullptr);
    Q_DECLARE_PRIVATE(PendingWeatherForecast)
};
}
