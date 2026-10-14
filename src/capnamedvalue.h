/*
 * SPDX-FileCopyrightText: 2022 Volker Krause <vkrause@kde.org>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef KWEATHERCORE_CAPNAMEDVALUE_H
#define KWEATHERCORE_CAPNAMEDVALUE_H

#include <kweathercore/kweathercore_export.h>

#include <QMetaType>
#include <QString>

namespace KWeatherCore
{

/*!
 * \class KWeatherCore::CAPNamedValue
 * \inmodule KWeatherCore
 * \brief The CAPNamedValue class represents CAP key/value pairs as found in area geo codes, alert event codes or alert parameters.
 *
 * This class is a key/value pair used for area geo codes, alert event codes or alert parameters.
 */
class KWEATHERCORE_EXPORT CAPNamedValue
{
    Q_GADGET
    /*!
     * \property KWeatherCore::CAPNamedValue::name
     * \brief Key name.
     */
    Q_PROPERTY(QString name MEMBER name)
    /*!
     * \property KWeatherCore::CAPNamedValue::value
     * \brief Value.
     */
    Q_PROPERTY(QString value MEMBER value)

public:
    QString name;
    QString value;
};
}

Q_DECLARE_METATYPE(KWeatherCore::CAPNamedValue)

#endif // KWEATHERCORE_CAPNAMEDVALUE_H
