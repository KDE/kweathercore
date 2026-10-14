/*
 * SPDX-FileCopyrightText: 2021 Han Young <hanyoung@protonmail.com>
 * SPDX-FileCopyrightText: 2021 Anjani Kumar <anjanik012@gmail.com>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include "capnamedvalue.h"
#include "kweathercore/kweathercore_export.h"
#include <QDateTime>
#include <QObject>
#include <QString>
#include <tuple>
#include <vector>

namespace KWeatherCore
{
class CAPAlertInfoPrivate;
class CAPArea;
class CAPResource;

/*!
 * \class KWeatherCore::CAPAlertInfo
 * \inmodule KWeatherCore
 * \brief The CAPAlertInfo class represents a single CAP alert message info element.
 *
 * This class represents a CAP alert message info element.
 * \sa CAPAlertMessage
 * See \l{https://docs.oasis-open.org/emergency/cap/v1.2/CAP-v1.2.html}{Common Alerting Protocol Version 1.2} §3.2.2
 */
class KWEATHERCORE_EXPORT CAPAlertInfo
{
    Q_GADGET
    Q_PROPERTY(QString headline READ headline)
    Q_PROPERTY(QString description READ description)
    Q_PROPERTY(QString event READ event)
    Q_PROPERTY(QDateTime effectiveTime READ effectiveTime)
    Q_PROPERTY(QDateTime onsetTime READ onsetTime)
    Q_PROPERTY(QDateTime expireTime READ expireTime)
    Q_PROPERTY(Categories categories READ categories)
    Q_PROPERTY(Urgency urgency READ urgency)
    Q_PROPERTY(Severity severity READ severity)
    Q_PROPERTY(Certainty certainty READ certainty)
    Q_PROPERTY(QString sender READ sender)
    Q_PROPERTY(QString instruction READ instruction)
    Q_PROPERTY(QString language READ language)
    Q_PROPERTY(QString languageDisplayName READ languageDisplayName)
    Q_PROPERTY(ResponseTypes responseTypes READ responseTypes)
    Q_PROPERTY(QString contact READ contact)
    Q_PROPERTY(QString web READ web)
    Q_PROPERTY(QString audience READ audience)
    Q_PROPERTY(std::vector<CAPResource> resources READ resources)

    Q_PROPERTY(bool hasGeometry READ hasGeometry STORED false)

public:
    /*!
     * \enum KWeatherCore::CAPAlertInfo::Category
     * \value Unknown
     *        (Default value if category is unknown.)
     * \value Geophysical
     *        Geophysical (inc. landslide)
     * \value Meteorological
     *        Meteorological (inc. flood)
     * \value Safety
     *        General emergency and public safety
     * \value Security
     *        Law enforcement, military, homeland and local/private security
     * \value Rescue
     *        Rescue and recovery
     * \value Fire
     *        Fire suppression and rescue
     * \value Health
     *        Medical and public health
     * \value Environmental
     *        Pollution and other environmental
     * \value Transport
     *        Public and private transportation
     * \value Infrastructure
     *        Utility, telecommunication, other non-transport infrastructure
     * \value CBRNE
     *        Chemical, Biological, Radiological, Nuclear, or High-Yield Explosive threat or attack
     * \value Other
     *        Other events
     */
    enum class Category {
        Unknown = 0,
        Geophysical = 0b1,
        Meteorological = 0b10,
        Safety = 0b100,
        Security = 0b1000,
        Rescue = 0b10000,
        Fire = 0b100000,
        Health = 0b1000000,
        Environmental = 0b10000000,
        Transport = 0b100000000,
        Infrastructure = 0b1000000000,
        CBRNE = 0b10000000000,
        Other = 0b100000000000
    };
    Q_DECLARE_FLAGS(Categories, Category)
    Q_FLAG(Categories)

    /*!
     * \enum KWeatherCore::CAPAlertInfo::Urgency
     * \value Immediate
     *        Responsive action SHOULD be taken immediately
     * \value Expected
     *        Responsive action SHOULD be taken soon (within the next hour)
     * \value Future
     *        Responsive action SHOULD be taken in the near future
     * \value Past
     *        Responsive action is no longer required
     * \value UnknownUrgency
     *        Urgency not known
     */
    enum class Urgency { Immediate, Expected, Future, Past, UnknownUrgency };
    Q_ENUM(Urgency)

    /*!
     * \enum KWeatherCore::CAPAlertInfo::Severity
     * \value Extreme
     *        Extraordinary threat to life or property
     * \value Severe
     *        Significant threat to life or property
     * \value Moderate
     *        Possible threat to life or property
     * \value Minor
     *        Minimal to no known threat to life or property
     * \value UnknownSeverity
     *        Severity unknown
     */
    enum class Severity { Extreme, Severe, Moderate, Minor, UnknownSeverity };
    Q_ENUM(Severity)

    /*!
     * \enum KWeatherCore::CAPAlertInfo::Certainty
     * \value Observed
     *        Determined to have occured or to be ongoing
     * \value Likely
     *        Likely (p > ~50%)
     * \value Possible
     *        Possible but not likely (p <= 50%)
     * \value Unlikely
     *        Not expected to occur (p ~ 0)
     * \value UnknownCertainty
     *        Certainty unknown
     */
    enum class Certainty { Observed, Likely, Possible, Unlikely, UnknownCertainty };
    Q_ENUM(Certainty)

    /*!
     * \enum KWeatherCore::CAPAlertInfo::ResponseType
     * \value UnknownResponseType
     *        (Default if response type is unknown.)
     * \value Shelter
     *        Take shelter in place or per \l instruction
     * \value Evacuate
     *        Relocate as instructed in the \l instruction
     * \value Prepare
     *        Make preparations per the \l instruction
     * \value Execute
     *        Execute a pre-planned activity identified in \l instruction
     * \value Avoid
     *        Avoid the subject event as per the \l instruction
     * \value Monitor
     *        Attend to information sources as described in \l instruction
     * \value Assess
     *        Evaluate the information in this message. (This value SHOULD NOT be used in public warning applications.)
     * \value AllClear
     *        The subject event no longer poses a threat or concern and any follow on action is described in \l instruction
     * \value None
     *        No action recommended.
     */
    enum class ResponseType {
        UnknownResponseType = 0,
        Shelter = 1 << 0,
        Evacuate = 1 << 1,
        Prepare = 1 << 2,
        Execute = 1 << 3,
        Avoid = 1 << 4,
        Monitor = 1 << 5,
        Assess = 1 << 6,
        AllClear = 1 << 7,
        None = 1 << 8,
    };
    Q_DECLARE_FLAGS(ResponseTypes, ResponseType)
    Q_FLAG(ResponseTypes)

    CAPAlertInfo();
    CAPAlertInfo(const CAPAlertInfo &other);
    CAPAlertInfo(CAPAlertInfo &&other) noexcept;
    ~CAPAlertInfo();
    /*!
     * \property KWeatherCore::CAPAlertInfo::event
     * \brief The text denoting the type of the subject event.
     */
    QString event() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::effectiveTime
     * \brief The effective time of the information of the alert message.
     * \sa onsetTime, expireTime
     */
    QDateTime effectiveTime() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::onsetTime
     * \brief The expected time of the beginning of the subject event.
     * \sa effectiveTime, expireTime
     */
    QDateTime onsetTime() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::expireTime
     * \brief The expiry time of the information of the alert message.
     * \sa effectiveTime, onsetTime
     */
    QDateTime expireTime() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::headline
     * \brief The text headline of the alert message.
     * \sa description, instruction
     */
    QString headline() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::description
     * \brief Description of the subject event.
     * \sa headline, instruction
     */
    QString description() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::instruction
     * \brief Description of the recommended action to be taken by recipients of the alert message.
     * \sa headline, description, responseTypes
     */
    QString instruction() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::sender
     * \brief The identifier of the sender of the alert.
     */
    QString sender() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::language
     * \brief The code denoting the language of the info sub-element of the alert message.
     *
     * A natural language identifier per [RFC 3066].
     * Defaults to "en-US".
     * \sa languageDisplayName
     */
    QString language() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::languageDisplayName
     * \brief A human-readable representation of language().
     * \since 25.12
     * \sa language
     */
    [[nodiscard]] QString languageDisplayName() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::categories
     * \brief The categories of the subject event.
     *
     * Defaults to \c Unknown.
     */
    Categories categories() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::urgency
     * \brief The urgency of the subject event.
     *
     * Defaults to \c UnknownUrgency.
     * \sa severity, certainty
     */
    Urgency urgency() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::severity
     * \brief The severity of the subject event.
     *
     * Defaults to \c UnknownSeverity.
     * \sa urgency, certainty
     */
    Severity severity() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::certainty
     * \brief The certainty of the subject event.
     *
     * Defaults to \c UnknownCertainty.
     * \sa urgency, severity
     */
    Certainty certainty() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::responseTypes
     * \brief The type of action recommended for the target audience of the alert.
     * \sa instruction
     */
    ResponseTypes responseTypes() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::contact
     * \brief A description of the contact for follow-up and confirmation of the alert message.
     */
    QString contact() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::web
     * \brief A link associating additional information with the alert message.
     */
    QString web() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::audience
     * \brief The description of the intended audience of the alert message.
     * \since 25.12
     */
    [[nodiscard]] QString audience() const;

    /*!
     * Returns system-specific additional parameters associated with the alert message.
     */
    const std::vector<CAPNamedValue> &parameters() const;

    /*!
     * Returns the areas targeted by the alert message.
     */
    const std::vector<CAPArea> &areas() const;

    /*!
     * Returns system-specific codes identifying the event types.
     */
    const std::vector<CAPNamedValue> &eventCodes() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::resources
     * \brief Additional resource files with supplemental information.
     */
    const std::vector<CAPResource> &resources() const;

    /*!
     * \property KWeatherCore::CAPAlertInfo::hasGeometry
     * \brief Whether this alert has any area geometry.
     *
     * \c true if there is at least one CAPArea with at least one polygon
     * or circle geometry (which implies that intersection tests or map display are possible).
     * \since 25.12
     */
    [[nodiscard]] bool hasGeometry() const;

    // Setters are only for internal use by CAPParser.

    void setHeadline(const QString &headline);
    void setDescription(const QString &description);
    void setInstruction(const QString &instruction);
    void setSender(const QString &sender);
    void setLanguage(const QString &language);
    void addCategory(Category category);
    void setEvent(const QString &event);
    void setEffectiveTime(const QDateTime &time);
    void setOnsetTime(const QDateTime &time);
    void setExpireTime(const QDateTime &time);
    void setUrgency(Urgency urgency);
    void setSeverity(Severity severity);
    void setCertainty(Certainty certainty);
    void addResponseType(ResponseType responseType);
    void setContact(const QString &contact);
    void setWeb(const QString &web);
    void setAudience(const QString &audience);
    void addParameter(CAPNamedValue &&param);
    void addArea(CAPArea &&area);
    void addEventCode(CAPNamedValue &&code);
    void addResource(CAPResource &&res);

    CAPAlertInfo &operator=(const CAPAlertInfo &other);
    CAPAlertInfo &operator=(CAPAlertInfo &&other) noexcept;

private:
    QSharedDataPointer<CAPAlertInfoPrivate> d;
};
}

Q_DECLARE_OPERATORS_FOR_FLAGS(KWeatherCore::CAPAlertInfo::Categories)
Q_DECLARE_OPERATORS_FOR_FLAGS(KWeatherCore::CAPAlertInfo::ResponseTypes)
