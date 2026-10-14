/*
 * SPDX-FileCopyrightText: 2021 Anjani Kumar <anjanik012@gmail.com>
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include "kweathercore/kweathercore_export.h"

#include <QDateTime>
#include <QMetaType>
#include <QSharedDataPointer>
#include <vector>

namespace KWeatherCore
{
class CAPAlertInfo;
class CAPAlertMessagePrivate;
class CAPReference;
/*!
 * \class KWeatherCore::CAPAlertMessage
 * \inmodule KWeatherCore
 * \brief The CAPAlertMessage class represents a single CAP Alert Message.
 *
 * This class contains the information of a parsed CAP alert message.
 * \sa CAPAlertInfo
 * See \l{https://docs.oasis-open.org/emergency/cap/v1.2/CAP-v1.2.html}{Common Alerting Protocol Version 1.2} §3.2.1
 */
class KWEATHERCORE_EXPORT CAPAlertMessage
{
    Q_GADGET
    Q_PROPERTY(QString identifier READ identifier)
    Q_PROPERTY(QString sender READ sender)
    Q_PROPERTY(QDateTime sentTime READ sentTime)
    Q_PROPERTY(QString note READ note)
    Q_PROPERTY(Status status READ status)
    Q_PROPERTY(MessageType messageType READ messageType)
    Q_PROPERTY(Scope scope READ scope)
    Q_PROPERTY(QStringList addresses READ addresses)
    Q_PROPERTY(QStringList codes READ codes)
    Q_PROPERTY(std::vector<CAPAlertInfo> alertInfos READ alertInfos)
    Q_PROPERTY(quint64 preferredInfoIndexForLocale READ preferredInfoIndexForLocale)
public:
    /*!
     * \enum KWeatherCore::CAPAlertMessage::Status
     * The code denoting the appropriate handling of the alert message.
     * \value UnknownStatus
     *        (Default value if status is unknown.)
     * \value Actual
     *        Actionable by all targeted recipients
     * \value Exercise
     *        Actionable only by designated exercise participants
     * \value System
     *        For messages that support alert network internal functions
     * \value Test
     *        Technical testing only, all recipients disregard
     * \value Draft
     *        A preliminary template or draft, not actionable in its current form
     */
    enum class Status {
        UnknownStatus,
        Actual,
        Exercise,
        System,
        Test,
        Draft,
    };
    Q_ENUM(Status)

    /*!
     * \enum KWeatherCore::CAPAlertMessage::MessageType
     * \value UnknownMessageType
     *        (Default value if status is unknown.)
     * \value Alert
     *        Initial information requiring attention by targeted recipients
     * \value Update
     *        Updates and supercedes the earlier message(s) identified in references()
     * \value Cancel
     *        Cancels the earlier message(s) identified in references()
     * \value Acknowledge
     *        Acknowledges receipt and acceptance of the message(s) identified in references()
     * \value Error
     *        Indicates rejection of the message(s) identified in references()
     */
    enum class MessageType {
        UnknownMessageType,
        Alert,
        Update,
        Cancel,
        Acknowledge,
        Error,
    };
    Q_ENUM(MessageType)

    /*!
     * \enum KWeatherCore::CAPAlertMessage::Scope
     * \value UnknownScope
     *        (Default value if scope is unknown.)
     * \value Public
     *        For general dissemination to unrestricted audiences
     * \value Restricted
     *        For dissemination only to users with a known operational requirement
     * \value Private
     *        For dissemination only to specified addresses
     */
    enum class Scope {
        UnknownScope,
        Public,
        Restricted,
        Private,
    };
    Q_ENUM(Scope)

    /*!
     * Default constructor, Status, MessageType, Scope
     * are set to Unknown.
     */
    CAPAlertMessage();
    CAPAlertMessage(const CAPAlertMessage &other);
    CAPAlertMessage(CAPAlertMessage &&other) noexcept;
    ~CAPAlertMessage();

    /*!
     * \property KWeatherCore::CAPAlertMessage::identifier
     * \brief The unique alert message identifier.
     */
    QString identifier() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::sender
     * \brief The identifier of the sender of the alert message.
     */
    QString sender() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::sentTime
     * \brief The time and date of the origination of the alert message.
     */
    QDateTime sentTime() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::status
     * \brief The code denoting the appropriate handling of the alert message.
     *
     * Defaults to \l UnknownStatus.
     */
    Status status() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::messageType
     * \brief The code denoting the nature of the alert message.
     *
     * Defaults to \l UnknownMessageType.
     */
    MessageType messageType() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::scope
     * \brief The code denoting the intended distribution of the alert message.
     *
     * Defaults to \l UnknownScope.
     */
    Scope scope() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::addresses
     * \brief The addressees of the alert, for messages with \l Private scope.
     * \since 25.12
     */
    [[nodiscard]] QStringList addresses() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::codes
     * \brief Feed-defined message codes.
     * \since 25.12
     */
    [[nodiscard]] QStringList codes() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::note
     * \brief The text describing the purpose or significance of the alert message.
     *
     * Relevant for \l Exercise and \l Error status.
     */
    QString note() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::alertInfos
     * \brief The alert info elements of this alert message.
     * \sa CAPAlertInfo
     */
    const std::vector<CAPAlertInfo> &alertInfos() const;

    /*!
     * \property KWeatherCore::CAPAlertMessage::preferredInfoIndexForLocale
     * \brief The index of the preferred CAPAlertInfo for the current locale in alertInfos.
     * \since 25.12
     */
    [[nodiscard]] std::size_t preferredInfoIndexForLocale() const;

    /*!
     * Returns references to previous CAP alert messages.
     * Relevant for \l Update, \l Cancel and \l Acknowledge message types.
     */
    const std::vector<CAPReference> &references() const;

    /*!
     * Returns the reference of this CAP alert message.
     * \sa references
     */
    CAPReference ownReference() const;

    // Setters are only for internal use by CAPParser.

    void setIdentifier(const QString &identifier);
    void setSender(const QString &sender);
    void setSentTime(const QDateTime &dateTime);
    void setStatus(Status status);
    void setMessageType(MessageType msgType);
    void setScope(Scope scope);
    void setAddresses(const QStringList &addresses);
    void addCode(const QString &code);
    void setNote(const QString &note);
    void addInfo(CAPAlertInfo &&alertInfo);
    void setReferences(std::vector<CAPReference> &&references);

    CAPAlertMessage &operator=(const CAPAlertMessage &other);
    CAPAlertMessage &operator=(CAPAlertMessage &&other) noexcept;

private:
    QSharedDataPointer<CAPAlertMessagePrivate> d;
};
}

Q_DECLARE_METATYPE(KWeatherCore::CAPAlertMessage)
