#pragma once

#include <QtCore/QObject>
#include <QtCore/QVariant>
#include <QtQmlIntegration/QtQmlIntegration>

class Fact;
class Vehicle;

class FlightHealth : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("")

    Q_PROPERTY(int satCount READ satCount NOTIFY satCountChanged)

public:
    explicit FlightHealth(QObject *parent = nullptr);
    ~FlightHealth() override;

    int satCount() const { return _satCount; }

signals:
    void satCountChanged();

private slots:
    void _setActiveVehicle(Vehicle *vehicle);
    void _gpsCountChanged(const QVariant &value);

private:
    Vehicle *_vehicle      = nullptr;
    Fact    *_gpsCountFact = nullptr;
    int      _satCount     = 0;
};