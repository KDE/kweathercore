/*
 * SPDX-FileCopyrightText: 2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2021 Anjani Kumar <anjanik012@gmail.com>
 * SPDX-FileCopyrightText: 2022 Volker Krause <vkrause@kde.org>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef KWEATHERCORE_CAPAREA_H
#define KWEATHERCORE_CAPAREA_H

#include "capnamedvalue.h"
#include <kweathercore/kweathercore_export.h>

#include <QMetaType>
#include <QSharedDataPointer>

#include <cmath>

namespace KWeatherCore
{

/*!
 * \class KWeatherCore::CAPCoordinate
 * \inmodule KWeatherCore
 * \brief The CAPCoordinate class contains a geographic coordinate pair as part of a polygon.
 *
 * This class contains a pair of coordinates representing latitude and longitude.
 */
class CAPCoordinate
{
public:
    /*!
     * \variable KWeatherCore::CAPCoordinate::latitude
     * \brief The latitude coordinate.
     *
     * Defaults to NAN.
     */
    float latitude = NAN;
    /*!
     * \variable KWeatherCore::CAPCoordinate::longitude
     * \brief The longitude coordinate.
     *
     * Defaults to NAN.
     */
    float longitude = NAN;
};

/*!
 * \typealias KWeatherCore::CAPPolygon
 * Geographic polygon describing the target area of a CAP alert message.
 * Synonym for std::vector<CAPCoordinate>.
 */
using CAPPolygon = std::vector<CAPCoordinate>;

/*!
 * \class KWeatherCore::CAPCircle
 * \inmodule KWeatherCore
 * \brief The CAPCircle class represents a geographic circle describing the target area of a CAP alert message.
 *
 * This class contains a pair of coordinates and a radius that describe a circle.
 */
class KWEATHERCORE_EXPORT CAPCircle
{
    Q_GADGET
    /*!
     * \property KWeatherCore::CAPCircle::latitude
     * \brief The latitude of the center of this circle.
     *
     * Defaults to NAN.
     */
    Q_PROPERTY(float latitude MEMBER latitude)
    /*!
     * \property KWeatherCore::CAPCircle::longitude
     * \brief The longitude of the center of this circle.
     *
     * Defaults to NAN.
     */
    Q_PROPERTY(float longitude MEMBER longitude)
    /*!
     * \property KWeatherCore::CAPCircle::radius
     * \brief The radius of this circle in kilometers.
     *
     * Defaults to NAN.
     */
    Q_PROPERTY(float radius MEMBER radius)

public:
    float latitude = NAN;
    float longitude = NAN;
    float radius = NAN;
};

class CAPAreaPrivate;

/*!
 * \class KWeatherCore::CAPArea
 * \inmodule KWeatherCore
 * \brief The CAPArea class describes the affected area of a CAP alert message.
 *
 * This class describes the affected area of a CAP alert message.
 * See \l{https://docs.oasis-open.org/emergency/cap/v1.2/CAP-v1.2.html}{Common Alerting Protocol Version 1.2} §3.2.4
 */
class KWEATHERCORE_EXPORT CAPArea
{
    Q_GADGET
    Q_PROPERTY(QString description READ description)
    Q_PROPERTY(float altitude READ altitude)
    Q_PROPERTY(float ceiling READ ceiling)
public:
    CAPArea();
    CAPArea(const CAPArea &other);
    CAPArea(CAPArea &&other) noexcept;
    ~CAPArea();
    CAPArea &operator=(const CAPArea &other);
    CAPArea &operator=(CAPArea &&other) noexcept;

    /*!
     * \property KWeatherCore::CAPArea::description
     * \brief A text description of the message target area.
     */
    QString description() const;
    void setDescription(const QString &areaDesc);

    /*!
     * Returns geographic polygon(s) delineating the message target area.
     */
    const std::vector<CAPPolygon> &polygons() const;
    void addPolygon(CAPPolygon &&polygon);

    /*!
     * Returns geographic circle(s) delineating the message target area.
     */
    const std::vector<CAPCircle> &circles() const;
    void addCircle(CAPCircle &&circle);

    /*!
     * Returns any geographically-based code to describe a message target area, as a key/value pair.
     */
    const std::vector<CAPNamedValue> &geoCodes() const;
    void addGeoCode(CAPNamedValue &&geoCode);

    /*!
     * \property KWeatherCore::CAPArea::altitude
     * \brief The specific or minimum altitude of the affected area in feet above mean sea level.
     *
     * Defaults to NAN.
     */
    float altitude() const;
    void setAltitude(float altitude);

    /*!
     * \property KWeatherCore::CAPArea::ceiling
     * \brief The maximum altitude of the affected area in feet above mean sea level.
     *
     * Defaults to NAN.
     */
    float ceiling() const;
    void setCeiling(float ceiling);

private:
    QSharedDataPointer<CAPAreaPrivate> d;
};

}

Q_DECLARE_METATYPE(KWeatherCore::CAPCircle)
Q_DECLARE_METATYPE(KWeatherCore::CAPArea)

#endif // KWEATHERCORE_CAPAREA_H
