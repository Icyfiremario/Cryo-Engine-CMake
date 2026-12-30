#ifndef BEAPP_H
#define BEAPP_H

// STD
#include <memory>
#include <string>

class CEApp
{
public:

    CEApp() = default;
    virtual ~CEApp() = default;

    virtual void run() = 0;

private:
};


#endif //BEAPP_H