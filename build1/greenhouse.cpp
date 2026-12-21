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

int main()
{
    TempSensor s{ "GH-1" };
    s.getId();
    s.getC();
    s.PrintLine();
    s.sample(21.5);
    s.getC();
    s.PrintLine();
    s.sample(200.0);
    s.getC();
     s.PrintLine();
     s.sample(-12.3);
     s.getC();
     s.PrintLine();
    //  s.tenthsC = 999;
      s.getC();


      Heater c {};
       std::cout << std::boolalpha << c.isOn() << '\n';
      c.setPower(60);
      std::cout << c.getPower() << '\n';
      std::cout << std::boolalpha << c.isOn() << '\n';
      c.setPower(150);
       std::cout << c.getPower() << '\n';
      std::cout << std::boolalpha << c.isOn() << '\n';
       std::cout << c.getPower() << '\n';
      c.setPower(-5);
       std::cout << c.getPower() << '\n';
      std::cout << std::boolalpha << c.isOn() << '\n';
    return 0;
}