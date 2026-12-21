#include <iostream>
#include <string>
#include <cassert>
// #include <cmath>

// This class is a senor that read facts.
class TempSensor
{
    public:
        TempSensor(const std::string& sensorId)
            : id{ sensorId }
            {
                assert(!id.empty() &&  "Sensor id must not be empty");

            }

        void sample(double newC)
        {
            if( newC < -40.0 || newC > 85.0){ return; }
            tenthsC = static_cast<int>(std::lround(newC * 10.0));

        }

        double getC() const
        {
            return tenthsC / 10.0;
        }

        const std::string& getId() const
        {
            return id;
        }
        void PrintLine() {
            std::cout << "Name: " << getId() << " celsius=" << getC() << '\n';
        }
    private:
        const std::string id;
        int tenthsC{ 200 };
};


class Heater
{
    public:


        void setPower(int p) 
        {
            if(p < 0) { powerPercent = 0;}
            else if(p > 100) { powerPercent = 100;}
            else {powerPercent = p;}

        }
        int getPower() const
        {
            return powerPercent;
        }
        bool isOn() const
        {
            return powerPercent != 0;
        }

    private:
        int powerPercent{ 0 };
};

class Greenhouse 
{
    public:
        Greenhouse( const std::string& sensorId, double target = 22.0, double tolerance = 1.5)
            : 
            sensor{ sensorId }, 
            heater{},
            fanOn{false},
            targetC{ (target < 10.0) ? 10.0 : (target > 35.0 ? 35.0 : target) }, 
            toleranceC{ tolerance}
            {}

            void report() const
            {
                std::cout << "[" << sensor.getId() <<"]  temp " << sensor.getC() 
                << " C |  target " << targetC << "  | heater " 
                 << heater.getPower() << "%  |  fan " << (fanOn ? "on" : "off") << '\n';
                 (void)toleranceC;

            }
            void tick(double measuredC)
            {
                sensor.sample(measuredC);
               double temp{sensor.getC()};
               if(temp < targetC - toleranceC)
               {
                //std::cout << "too cold." << '\n';
                heater.setPower(100);
                fanOn = false;
                
               }
               else if(temp  > targetC + toleranceC)
               {
                heater.setPower(0);
                fanOn = true;
                //std::cout << "too hot." << '\n';
               }
               else {
                heater.setPower(30);
                fanOn = false;

               }
            }
            



    private:
        TempSensor sensor;
        Heater heater;
        bool fanOn{ false};
        double targetC;
        double toleranceC;
};
int main()
{
    // Test 1 – normal creation + report
    Greenhouse gh("GH-1");
    gh.report();

    // Test 2 – cold reading
    gh.tick(18.0);
    gh.report();

    // Test 3 – hot reading
    gh.tick(27.0);
    gh.report();

    return 0;
}