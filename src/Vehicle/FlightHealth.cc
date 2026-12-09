#include "FlightHealth.h"

#include "Fact.h"
#include "FactGroup.h"
#include "MultiVehicleManager.h"
#include "Vehicle.h"

FlightHealth::FlightHealth(QObject *parent)
    : QObject(parent)
{
    connect(MultiVehicleManager::instance(), &MultiVehicleManager::activeVehicleChanged,
            this, &FlightHealth::_setActiveVehicle);
    _setActiveVehicle(MultiVehicleManager::instance()->activeVehicle());
}

FlightHealth::~FlightHealth() = default;

void FlightHealth::_setActiveVehicle(Vehicle *vehicle)
{
    if (_vehicle == vehicle) {
        return;
    }

    if (_gpsCountFact) {
        disconnect(_gpsCountFact, &Fact::valueChanged, this, &FlightHealth::_gpsCountChanged);
        _gpsCountFact = nullptr;
    }

    _vehicle = vehicle;
    _satCount = 0;

    if (_vehicle) {
        FactGroup *gps = _vehicle->gpsFactGroup();
        if (gps) {
            _gpsCountFact = gps->getFact(QStringLiteral("count"));
            if (_gpsCountFact) {
                connect(_gpsCountFact, &Fact::valueChanged, this, &FlightHealth::_gpsCountChanged);
                _satCount = _gpsCountFact->cookedValue().toInt();
            }
        }
    }

    emit satCountChanged();
}

void FlightHealth::_gpsCountChanged(const QVariant &value)
{
    const int sats = value.toInt();
    if (sats != _satCount) {
        _satCount = sats;
        emit satCountChanged();
    }
}