#include "FlightHealth.h"

#include <algorithm>

#include <QtCore/QStringList>

#include "BatteryFactGroupListModel.h"
#include "Fact.h"
#include "FactGroup.h"
#include "MultiVehicleManager.h"
#include "QmlObjectListModel.h"
#include "Vehicle.h"
#include "VehicleLinkManager.h"

// Thresholds (tune to taste)
static constexpr int kBatteryWarningPercent  = 30;
static constexpr int kBatteryCriticalPercent = 15;
static constexpr int kGpsWarningSats         = 6;
static constexpr int kGpsCriticalSats        = 4;

FlightHealth::FlightHealth(QObject *parent)
    : QObject(parent)
{
    connect(MultiVehicleManager::instance(), &MultiVehicleManager::activeVehicleChanged,
            this, &FlightHealth::_setActiveVehicle);
    _setActiveVehicle(MultiVehicleManager::instance()->activeVehicle());
}

FlightHealth::~FlightHealth() = default;

QString FlightHealth::_colorForState(HealthState state)
{
    switch (state) {
    case HealthCritical: return QStringLiteral("#F44336");   // red
    case HealthWarning:  return QStringLiteral("#FFB300");   // amber
    case HealthOk:       return QStringLiteral("#4CAF50");   // green
    }
    return QStringLiteral("#4CAF50");
}

void FlightHealth::_setActiveVehicle(Vehicle *vehicle)
{
    if (_vehicle == vehicle) {
        return;
    }

    if (_batteryPercentFact) {
        disconnect(_batteryPercentFact, &Fact::valueChanged, this, &FlightHealth::_batteryPercentChanged);
        _batteryPercentFact = nullptr;
    }
    if (_gpsCountFact) {
        disconnect(_gpsCountFact, &Fact::valueChanged, this, &FlightHealth::_gpsCountChanged);
        _gpsCountFact = nullptr;
    }
    if (_linkManager) {
        disconnect(_linkManager, &VehicleLinkManager::communicationLostChanged, this, &FlightHealth::_communicationLostChanged);
        _linkManager = nullptr;
    }

    _vehicle        = vehicle;
    _batteryPercent = 0;
    _gpsSats        = 0;
    _linkOk         = true;

    if (_vehicle) {
        FactGroup *gps = _vehicle->gpsFactGroup();
        if (gps) {
            _gpsCountFact = gps->getFact(QStringLiteral("count"));
            if (_gpsCountFact) {
                connect(_gpsCountFact, &Fact::valueChanged, this, &FlightHealth::_gpsCountChanged);
                _gpsSats = _gpsCountFact->cookedValue().toInt();
            }
        }

        QmlObjectListModel *batteries = _vehicle->batteries();
        if (batteries && batteries->count() > 0) {
            BatteryFactGroup *battery = batteries->value<BatteryFactGroup*>(0);
            if (battery) {
                _batteryPercentFact = battery->percentRemaining();
                if (_batteryPercentFact) {
                    connect(_batteryPercentFact, &Fact::valueChanged, this, &FlightHealth::_batteryPercentChanged);
                    _batteryPercent = _batteryPercentFact->cookedValue().toInt();
                }
            }
        }

        _linkManager = _vehicle->vehicleLinkManager();
        if (_linkManager) {
            connect(_linkManager, &VehicleLinkManager::communicationLostChanged, this, &FlightHealth::_communicationLostChanged);
            _linkOk = !_linkManager->communicationLost();
        }
    }

    emit batteryPercentChanged();
    emit gpsSatsChanged();
    emit linkOkChanged();
    _recompute();
}

void FlightHealth::_batteryPercentChanged(const QVariant &value)
{
    const int percent = value.toInt();
    if (percent != _batteryPercent) {
        _batteryPercent = percent;
        emit batteryPercentChanged();
    }
    _recompute();
}

void FlightHealth::_gpsCountChanged(const QVariant &value)
{
    const int sats = value.toInt();
    if (sats != _gpsSats) {
        _gpsSats = sats;
        emit gpsSatsChanged();
    }
    _recompute();
}

void FlightHealth::_communicationLostChanged(bool lost)
{
    const bool ok = !lost;
    if (ok != _linkOk) {
        _linkOk = ok;
        emit linkOkChanged();
    }
    _recompute();
}

void FlightHealth::_recompute()
{
    HealthState batteryState = HealthOk;
    if (_batteryPercentFact) {
        if (_batteryPercent < kBatteryCriticalPercent) {
            batteryState = HealthCritical;
        } else if (_batteryPercent < kBatteryWarningPercent) {
            batteryState = HealthWarning;
        }
    }

    HealthState gpsState = HealthOk;
    if (_gpsCountFact) {
        if (_gpsSats < kGpsCriticalSats) {
            gpsState = HealthCritical;
        } else if (_gpsSats < kGpsWarningSats) {
            gpsState = HealthWarning;
        }
    }

    const HealthState linkState = _linkOk ? HealthOk : HealthCritical;
    const HealthState overall   = std::max({batteryState, gpsState, linkState});

    if (batteryState != _batteryState) { _batteryState = batteryState; emit batteryStateChanged(); }
    if (gpsState != _gpsState)         { _gpsState = gpsState;         emit gpsStateChanged(); }
    if (linkState != _linkState)       { _linkState = linkState;       emit linkStateChanged(); }
    if (overall != _overall)           { _overall = overall;           emit overallChanged(); }

    // Banner text reflects the current set of active problems. It only changes
    // when that set changes, so the same alert is never emitted twice.
    QString message;
    if (overall != HealthOk) {
        QStringList issues;
        if (batteryState == HealthCritical)     issues << QStringLiteral("BATTERY CRITICAL");
        else if (batteryState == HealthWarning) issues << QStringLiteral("BATTERY LOW");
        if (gpsState == HealthCritical)         issues << QStringLiteral("GPS LOST");
        else if (gpsState == HealthWarning)     issues << QStringLiteral("GPS WEAK");
        if (linkState == HealthCritical)        issues << QStringLiteral("LINK LOST");
        message = issues.join(QStringLiteral("  |  "));
    }

    if (message != _alert) {
        _alert = message;
        emit alertChanged();
    }
}