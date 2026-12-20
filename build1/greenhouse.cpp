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
     s.tenthsC = 999;
      s.getC();
    return 0;
}