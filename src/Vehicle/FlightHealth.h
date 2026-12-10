#pragma once

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QVariant>
#include <QtQmlIntegration/QtQmlIntegration>

class Fact;
class FactGroup;
class QmlObjectListModel;
class Vehicle;
class VehicleLinkManager;

class FlightHealth : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("")

public:
    enum HealthState {
        HealthOk,
        HealthWarning,
        HealthCritical
    };
    Q_ENUM(HealthState)

    explicit FlightHealth(QObject *parent = nullptr);
    ~FlightHealth() override;

    int         batteryPercent() const { return _batteryPercent; }
    int         gpsSats()        const { return _gpsSats; }
    bool        linkOk()         const { return _linkOk; }
    HealthState batteryState()   const { return _batteryState; }
    HealthState gpsState()       const { return _gpsState; }
    HealthState linkState()      const { return _linkState; }
    HealthState overall()        const { return _overall; }
    QString     alert()          const { return _alert; }
    QString     batteryColor()  const { return _colorForState(_batteryState); }
    QString     gpsColor()      const { return _colorForState(_gpsState); }
    QString     linkColor()      const { return _colorForState(_linkState); }
    QString     overallColor()  const { return _colorForState(_overall); }

    Q_PROPERTY(int         batteryPercent READ batteryPercent NOTIFY batteryPercentChanged)
    Q_PROPERTY(int         gpsSats        READ gpsSats        NOTIFY gpsSatsChanged)
    Q_PROPERTY(bool        linkOk         READ linkOk         NOTIFY linkOkChanged)
    Q_PROPERTY(HealthState batteryState   READ batteryState   NOTIFY batteryStateChanged)
    Q_PROPERTY(HealthState gpsState       READ gpsState       NOTIFY gpsStateChanged)
    Q_PROPERTY(HealthState linkState      READ linkState      NOTIFY linkStateChanged)
    Q_PROPERTY(HealthState overall        READ overall        NOTIFY overallChanged)
    Q_PROPERTY(QString     alert          READ alert          NOTIFY alertChanged)
    Q_PROPERTY(QString     batteryColor   READ batteryColor   NOTIFY batteryStateChanged)
    Q_PROPERTY(QString     gpsColor       READ gpsColor       NOTIFY gpsStateChanged)
    Q_PROPERTY(QString     linkColor      READ linkColor      NOTIFY linkStateChanged)
    Q_PROPERTY(QString     overallColor   READ overallColor   NOTIFY overallChanged)

    static QString _colorForState(HealthState state);

signals:
    void batteryPercentChanged();
    void gpsSatsChanged();
    void linkOkChanged();
    void batteryStateChanged();
    void gpsStateChanged();
    void linkStateChanged();
    void overallChanged();
    void alertChanged();

private slots:
    void _setActiveVehicle(Vehicle *vehicle);
    void _batteryPercentChanged(const QVariant &value);
    void _gpsCountChanged(const QVariant &value);
    void _gpsLockChanged(const QVariant &value);
    void _communicationLostChanged(bool lost);

private:
    void _recompute();

    Vehicle            *_vehicle           = nullptr;
    VehicleLinkManager *_linkManager       = nullptr;
    Fact               *_batteryPercentFact = nullptr;
    Fact               *_gpsCountFact       = nullptr;
    FactGroup          *_gpsGroup           = nullptr;
    Fact               *_gpsLockFact        = nullptr;

    int         _batteryPercent = 0;
    int         _gpsSats        = 0;
    int         _gpsLock        = 0;
    bool        _linkOk         = true;
    HealthState _batteryState   = HealthOk;
    HealthState _gpsState       = HealthOk;
    HealthState _linkState      = HealthOk;
    HealthState _overall        = HealthOk;
    QString     _alert;
};