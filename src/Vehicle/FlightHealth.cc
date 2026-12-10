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
    if (_gpsLockFact) {
        disconnect(_gpsLockFact, &Fact::valueChanged, this, &FlightHealth::_gpsLockChanged);
        _gpsLockFact = nullptr;
    }
    if (_linkManager) {
        disconnect(_linkManager, &VehicleLinkManager::communicationLostChanged, this, &FlightHealth::_communicationLostChanged);
        _linkManager = nullptr;
    }

    _vehicle        = vehicle;
    _batteryPercent = 0;
    _gpsSats        = 0;
    _gpsLock        = 0;
    _linkOk         = true;
    _gpsGroup       = nullptr;

    if (_vehicle) {
        _gpsGroup = _vehicle->gpsFactGroup();
        if (_gpsGroup) {
            _gpsCountFact = _gpsGroup->getFact(QStringLiteral("count"));
            if (_gpsCountFact) {
                connect(_gpsCountFact, &Fact::valueChanged, this, &FlightHealth::_gpsCountChanged);
                _gpsSats = _gpsCountFact->cookedValue().toInt();
            }
            _gpsLockFact = _gpsGroup->getFact(QStringLiteral("lock"));
            if (_gpsLockFact) {
                connect(_gpsLockFact, &Fact::valueChanged, this, &FlightHealth::_gpsLockChanged);
                _gpsLock = _gpsLockFact->cookedValue().toInt();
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