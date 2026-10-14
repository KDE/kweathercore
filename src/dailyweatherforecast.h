/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include <kweathercore/kweathercore_export.h>

#include "hourlyweatherforecast.h"

#include <QDate>
#include <QSharedDataPointer>

class QJsonObject;

namespace KWeatherCore
{

class DailyWeatherForecastPrivate;

/*!
 * \class KWeatherCore::DailyWeatherForecast
 * \inmodule KWeatherCore
 * \brief The DailyWeatherForecast class represents the weather forecast for a day.
 *
 * This class holds general weather conditions and hourly forecasts
 * for a day. All QDate/QDateTimes are in the location's timezone.
 * \sa HourlyWeatherForecast
 */
class KWEATHERCORE_EXPORT DailyWeatherForecast
{
    Q_GADGET
    Q_PROPERTY(qreal maxTemp READ maxTemp)
    Q_PROPERTY(qreal minTemp READ minTemp)
    Q_PROPERTY(qreal precipitation READ precipitation)
    Q_PROPERTY(qreal uvIndex READ uvIndex)
    Q_PROPERTY(qreal humidity READ humidity)
    Q_PROPERTY(qreal pressure READ pressure)
    Q_PROPERTY(QString weatherIcon READ weatherIcon)
    Q_PROPERTY(QString weatherDescription READ weatherDescription)
    Q_PROPERTY(QDateTime date READ dateTime)
public:
    /*!
     * Creates an invalid DailyWeatherForecast.
     */
    DailyWeatherForecast();
    explicit DailyWeatherForecast(const QDate &date);
    DailyWeatherForecast(const DailyWeatherForecast &other);
    ~DailyWeatherForecast();
    DailyWeatherForecast(DailyWeatherForecast &&other) noexcept;
    /*!
     * Returns this forecast as a QJsonObject.
     * \sa fromJson
     */
    QJsonObject toJson() const;
    /*!
     * Constructs a DailyWeatherForecast from the QJsonObject \a obj.
     * \sa toJson
     */
    static DailyWeatherForecast fromJson(const QJsonObject &obj);

    void setMaxTemp(double maxTemp);
    void setMinTemp(double minTemp);
    void setPrecipitation(double precipitation);
    void setUvIndex(double uvIndex);
    void setHumidity(double humidity);
    void setPressure(double pressure);
    void setWeatherIcon(const QString &icon);
    void setWeatherDescription(const QString &description);
    void setDate(const QDate &date);
    void setDate(const QDateTime &date);

    /*!
     * \property KWeatherCore::DailyWeatherForecast::maxTemp
     * \brief The day's maximum temperature in degrees Celsius.
     *
     * Defaults to the highest value a double can hold.
     */
    double maxTemp() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::minTemp
     * \brief The day's minimum temperature in degrees Celsius.
     *
     * Defaults to the lowest value a double can hold.
     */
    double minTemp() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::precipitation
     * \brief The day's precipitation amount in mm.
     *
     * Defaults to 0.
     */
    double precipitation() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::uvIndex
     * \brief The day's UV index in the range 0-1.
     *
     * Defaults to 0.
     */
    double uvIndex() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::humidity
     * \brief The day's relative humidity in percentage.
     *
     * Defaults to 0.
     */
    double humidity() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::pressure
     * \brief The day's pressure in hPa.
     *
     * Defaults to 0.
     */
    double pressure() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::weatherIcon
     * \brief The day's weather icon name.
     *
     * Defaults to "weather-none-available".
     */
    const QString &weatherIcon() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::weatherDescription
     * \brief The day's weather description.
     *
     * Defaults to "Unknown".
     */
    const QString &weatherDescription() const;

    /*!
     * Returns the date this forecast is for.
     *
     * Defaults to null.
     * \sa dateTime
     */
    const QDate &date() const;

    /*!
     * \property KWeatherCore::DailyWeatherForecast::date
     * \brief The date this forecast is for.
     *
     * Defaults to null.
     */
    QDateTime dateTime() const;

    /*!
     * Returns all HourlyWeatherForecasts belonging to this day.
     */
    const std::vector<HourlyWeatherForecast> &hourlyWeatherForecast() const;

    /*!
     * Sets the list of hourly weather forecasts to \a forecast.
     */
    void setHourlyWeatherForecast(std::vector<HourlyWeatherForecast> &&forecast);

    /*!
     * Returns this daily forecast with the hourly forecast \a forecast,
     * which should be for the same date, appended to it.
     * Appending a valid hourly forecast to an invalid daily forecast will make it valid.
     */
    DailyWeatherForecast &operator+=(HourlyWeatherForecast &&forecast);
    /*!
     * Returns \c true if \l date is the same as \a forecast's.
     */
    bool operator==(const DailyWeatherForecast &forecast) const;
    /*!
     * Returns \c true if \l date is earlier than \a forecast's.
     */
    bool operator<(const DailyWeatherForecast &forecast) const;

    DailyWeatherForecast &operator=(const DailyWeatherForecast &other);
    DailyWeatherForecast &operator=(DailyWeatherForecast &&other) noexcept;

private:
    QSharedDataPointer<DailyWeatherForecastPrivate> d;
};
}
