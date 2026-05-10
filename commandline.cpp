#include "commandline.h"


CommandLine::CommandLine(QObject *parent, FILE *fileHandler) : QObject(parent), inputStream(fileHandler)
{

}

void CommandLine::monitor()
{
    while(true)
    {
        QString value = inputStream.readLine();
        emit command(value);
    }
}
