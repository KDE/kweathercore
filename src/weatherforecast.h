/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include "dailyweatherforecast.h"
#include <QSharedData>
#include <kweathercore/kweathercore_export.h>

namespace KWeatherCore
{
/*!
 * \class KWeatherCore::WeatherForecast
 * \inmodule KWeatherCore
 * \brief The WeatherForecast class contains the weather information of one
 * location for multiple days.
 *
 * This class contains the weather information of a location for multiple days.
 * \sa WeatherForecastSource
 */

class KWEATHERCORE_EXPORT WeatherForecast
{
public:
    /*!
     * Constructs an empty WeatherForecast object.
     */
    WeatherForecast();
    WeatherForecast(const WeatherForecast &other);
    WeatherForecast(WeatherForecast &&) noexcept;
    WeatherForecast &operator=(const WeatherForecast &other);
    WeatherForecast &operator=(WeatherForecast &&) noexcept;
    ~WeatherForecast();
    /*!
     * Returns this WeatherForecast converted to a QJsonObject.
     * \sa fromJson
     */
    QJsonObject toJson() const;

    /*!
     * Constructs a WeatherForecast from the QJsonObject \a obj.
     * \sa toJson
     */
    static WeatherForecast fromJson(const QJsonObject &obj);

    /*!
     * Returns the daily weather forecasts.
     */
    const std::vector<DailyWeatherForecast> &dailyWeatherForecast() const;

    /*!
     * Returns the latitude.
     */
    double latitude() const;

    /*!
     * Returns the longitude.
     */
    double longitude() const;

    /*!
     * Returns the time this forecast object was created.
     * This value won't change once constructed.
     */
    const QDateTime &createdTime() const;

    /*!
     * Returns the IANA Time Zone ID.
     */
    const QString &timezone() const;

    /*!
     * Sets the coordinates to \a latitude, \a longitude.
     */
    void setCoordinate(double latitude, double longitude);

    /*!
     * Sets the timezone to \a timezone, a valid IANA Time Zone ID.
     */
    void setTimezone(QString timezone);

    /*!
     * Sets the list of daily weather forecasts to \a forecast.
     */
    void setDailyWeatherForecast(std::vector<DailyWeatherForecast> &&forecast);

    /*!
     * Adds the HourlyWeatherForecast \a forecast to this WeatherForecast.
     * A new day is created when required.
     */
    WeatherForecast &operator+=(HourlyWeatherForecast &&forecast);

private:
    void setCreatedTime(const QDateTime &date);
    class WeatherForecastPrivate;
    QSharedDataPointer<WeatherForecastPrivate> d;
};
}
