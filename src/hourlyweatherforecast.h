/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 * SPDX-FileCopyrightText: 2026 Viorel-Catalin Rapiteanu <rapiteanu.catalin@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include <kweathercore/kweathercore_export.h>

#include <QDateTime>
#include <QSharedDataPointer>

class QJsonObject;

namespace KWeatherCore
{
Q_NAMESPACE_EXPORT(KWEATHERCORE_EXPORT)
/*!
 * \enum KWeatherCore::WindDirection
 * \value N
 *        North
 * \value NW
 *        North-west
 * \value W
 *        West
 * \value SW
 *        South-west
 * \value S
 *        South
 * \value SE
 *        South-east
 * \value E
 *        East
 * \value NE
 *        North-east
 */
enum class WindDirection { N, NW, W, SW, S, SE, E, NE };
Q_ENUM_NS(WindDirection)

class HourlyWeatherForecastPrivate;

/*!
 * \class KWeatherCore::HourlyWeatherForecast
 * \inmodule KWeatherCore
 * \brief The HourlyWeatherForecast class represents the weather forecast for a hour.
 *
 * This class holds an hourly forecast.
 *
 * \sa DailyWeatherForecast
 */
class KWEATHERCORE_EXPORT HourlyWeatherForecast
{
    Q_GADGET
    Q_PROPERTY(QDateTime date READ date)
    Q_PROPERTY(QString weatherDescription READ weatherDescription)
    Q_PROPERTY(QString weatherIcon READ weatherIcon)
    Q_PROPERTY(QString neutralWeatherIcon READ neutralWeatherIcon)
    Q_PROPERTY(double windDirectionDegree READ windDirectionDegree)
    Q_PROPERTY(KWeatherCore::WindDirection windDirectionCardinal READ windDirectionCardinal STORED false)
    Q_PROPERTY(qreal temperature READ temperature)
    Q_PROPERTY(qreal pressure READ pressure)
    Q_PROPERTY(qreal windSpeed READ windSpeed)
    Q_PROPERTY(qreal humidity READ humidity)
    Q_PROPERTY(qreal fog READ fog)
    Q_PROPERTY(qreal uvIndex READ uvIndex)
    Q_PROPERTY(qreal precipitationAmount READ precipitationAmount)
    Q_PROPERTY(qreal dewPointTemperature READ dewPointTemperature)
public:
    /*!
     * Constructs a null forecast.
     */
    HourlyWeatherForecast();
    explicit HourlyWeatherForecast(const QDateTime &date);
    HourlyWeatherForecast(const HourlyWeatherForecast &other);
    HourlyWeatherForecast(HourlyWeatherForecast &&other) noexcept;
    ~HourlyWeatherForecast();

    /*!
     * Returns this forecast converted to a QJsonObject.
     * \sa fromJson
     */
    QJsonObject toJson() const;
    /*!
     * Constructs this from the QJsonObject \a obj.
     * \sa toJson
     */
    static HourlyWeatherForecast fromJson(const QJsonObject &obj);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::date
     * \brief The date of the forecast.
     */
    const QDateTime &date() const;
    void setDate(const QDateTime &date);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::weatherDescription
     * \brief The weather description.
     */
    const QString &weatherDescription() const;
    void setWeatherDescription(const QString &weatherDescription);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::weatherIcon
     * \brief The weather icon name.
     *
     * A Breeze icon if constructed by WeatherForecastSource.
     */
    const QString &weatherIcon() const;
    void setWeatherIcon(const QString &weatherIcon);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::neutralWeatherIcon
     * \brief The weather icon name without "day" or "night" attached.
     */
    const QString &neutralWeatherIcon() const;
    void setNeutralWeatherIcon(const QString &neutralWeatherIcon);

    /*!
     * \internal
     * Returns the internal icon symbolcode from api.met.no, normally you can ignore this.
     */
    const QString &symbolCode() const;
    /*!
     * \internal
     * Sets the internal icon symbolcode from api.met.no to \a symbolCode, normally you can ignore this.
     */
    void setSymbolCode(const QString &symbolCode);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::temperature
     * \brief The temperature in degrees Celsius.
     */
    double temperature() const;
    void setTemperature(double temperature);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::pressure
     * \brief The pressure in hPa.
     */
    double pressure() const;
    void setPressure(double pressure);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::windDirectionDegree
     * \brief The direction the wind is coming from in degrees.
     *
     * \sa https://en.wikipedia.org/wiki/Wind_direction
     * \sa windDirectionCardinal
     */
    double windDirectionDegree() const;
    void setWindDirectionDegree(double windDirection);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::windDirectionCardinal
     * \brief The cardinal direction the wind is coming from.
     *
     * \sa windDirectionDegree
     */
    WindDirection windDirectionCardinal() const;

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::windSpeed
     * \brief The wind speed in km/h.
     */
    double windSpeed() const;
    void setWindSpeed(double windSpeed);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::humidity
     * \brief The relative humidity percentage.
     */
    double humidity() const;
    void setHumidity(double humidity);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::fog
     * \brief The fog percentage.
     */
    double fog() const;
    void setFog(double fog);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::uvIndex
     * \brief The UV index in the range 0-1.
     */
    double uvIndex() const;
    void setUvIndex(double uvIndex);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::precipitationAmount
     * \brief The precipitation amount in mm.
     */
    double precipitationAmount() const;
    void setPrecipitationAmount(double precipitationAmount);

    /*!
     * \property KWeatherCore::HourlyWeatherForecast::dewPointTemperature
     * \brief The dew point in degrees Celsius.
     * \since 26.08
     */
    double dewPointTemperature() const;
    void setDewPointTemperature(double dewPointTemperature);

    /*!
     * Returns true if \l date, \l weatherIcon, and \l weatherDescription are the same.
     */
    bool operator==(const KWeatherCore::HourlyWeatherForecast &) const;
    HourlyWeatherForecast &operator=(const HourlyWeatherForecast &other);
    HourlyWeatherForecast &operator=(HourlyWeatherForecast &&other) noexcept;

private:
    QSharedDataPointer<HourlyWeatherForecastPrivate> d;
};
}
