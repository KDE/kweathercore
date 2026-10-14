/*
 * SPDX-FileCopyrightText: 2020-2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2020 Devin Lin <espidev@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include <QMetaType>
#include <QString>
#include <kweathercore/kweathercore_export.h>
#include <memory>
#include <optional>
namespace KWeatherCore
{
/*!
 * \class KWeatherCore::LocationQueryResult
 * \inmodule KWeatherCore
 * \brief The LocationQueryResult class represents a location query result.
 *
 * This is a class to hold general information about a location.
 *
 * \sa LocationQuery
 */
class KWEATHERCORE_EXPORT LocationQueryResult
{
    Q_GADGET
    Q_PROPERTY(qreal latitude READ latitude)
    Q_PROPERTY(qreal longitude READ longitude)
    Q_PROPERTY(QString toponymName READ toponymName)
    Q_PROPERTY(QString name READ name)
    Q_PROPERTY(QString countryCode READ countryCode)
    Q_PROPERTY(QString countryName READ countryName)
    Q_PROPERTY(QString geonameId READ geonameId)
public:
    // for QMetaType
    LocationQueryResult();
    /*!
     * Constructs a location result with the given
     * \a latitude, \a longitude, \a toponymName, \a name,
     * \a countryCode, \a geonameId, and \a subdivision.
     * \sa latitude, longitude, toponymName, name, countryCode, geonameId, subdivision.
     */
    LocationQueryResult(double latitude,
                        double longitude,
                        QString toponymName = QString(),
                        QString name = QString(),
                        QString countryCode = QString(),
                        QString geonameId = QString(),
                        std::optional<QString> subdivision = std::nullopt);
    LocationQueryResult(const LocationQueryResult &other);
    LocationQueryResult(LocationQueryResult &&other) noexcept;
    ~LocationQueryResult();
    LocationQueryResult &operator=(const LocationQueryResult &other);
    LocationQueryResult &operator=(LocationQueryResult &&other) noexcept;

    /*!
     * \property KWeatherCore::LocationQueryResult::latitude
     * \brief The latitude of the location.
     */
    double latitude() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::longitude
     * \brief The longitude of the location.
     */
    double longitude() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::toponymName
     * \brief The detailed toponym name of the location.
     */
    const QString &toponymName() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::name
     * \brief The short display name of the location.
     */
    const QString &name() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::countryCode
     * \brief The country code, follows no standard but should be unique.
     */
    const QString &countryCode() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::countryName
     * \brief The translated name of the country.
     */
    [[nodiscard]] QString countryName() const;

    /*!
     * \property KWeatherCore::LocationQueryResult::geonameId
     * \brief The internal unique id.
     */
    const QString &geonameId() const;

    /*!
     * Returns the country subdivision such as state, province, etc. Follows ISO 3166-2.
     */
    const std::optional<QString> &subdivision() const;

private:
    class LocationQueryResultPrivate;
    std::unique_ptr<LocationQueryResultPrivate> d;
};
}
Q_DECLARE_METATYPE(KWeatherCore::LocationQueryResult)
