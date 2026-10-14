/*
 * SPDX-FileCopyrightText: 2021 Anjani Kumar <anjanik012@gmail.com>
 * SPDX-FileCopyrightText: 2021 Han Young <hanyoung@protonmail.com>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include <kweathercore/kweathercore_export.h>

#include <QXmlStreamReader>

namespace KWeatherCore
{
class CAPAlertInfo;
class CAPAlertMessage;
class CAPArea;
class CAPNamedValue;
class CAPReference;
class CAPResource;

/*!
 * \class KWeatherCore::CAPParser
 * \inmodule KWeatherCore
 * \brief The CAPParser class is a parser for CAP alert messages.
 *
 * This class parses CAP alert message data.
 * See \l{https://docs.oasis-open.org/emergency/cap/v1.2/CAP-v1.2.html}{Common Alerting Protocol Version 1.2}
 */
class KWEATHERCORE_EXPORT CAPParser
{
public:
    /*!
     * Creates a parser for \a data.
     */
    explicit CAPParser(const QByteArray &data);
    /*!
     * Returns the parsed alert message.
     */
    CAPAlertMessage parse();

private:
    CAPAlertInfo parseInfo();
    CAPArea parseArea();
    CAPNamedValue parseNamedValue();
    std::vector<CAPReference> parseReferences(const QString &refsString);
    CAPResource parseResource();
    QXmlStreamReader m_xml;
};
}
