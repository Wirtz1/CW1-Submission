#ifndef io
#define io

int readpin(int portNum, int pin);
void writepin(int portNum, int pin, int val);
void pinDirectionSet(int portNum, int portDirection, int pin);
#endif