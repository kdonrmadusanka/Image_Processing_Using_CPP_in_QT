#include "DFSProcessor.h"

#include <QColor>
#include <chrono>

DFSProcessor::DFSProcessor()
{
    objects = 0;
    largest = 0;
    average = 0;
    time = 0;
}

bool DFSProcessor::isValid(QImage &image,
                           int x,
                           int y)
{
    // Check boundary
    if(x < 0 || y < 0)
        return false;


    if(x >= image.width() ||
        y >= image.height())
        return false;


    // Already visited
    if(visited[y][x])
        return false;


    // Check pixel color
    QColor color = image.pixelColor(x,y);


    // Black pixel = background
    if(color == Qt::black)
        return false;


    return true;
}

void DFSProcessor::dfs(QImage &image,
                       int x,
                       int y,
                       int &size)
{

    if(!isValid(image,x,y))
        return;


    visited[y][x] = true;


    size++;


    // Right
    dfs(image,x+1,y,size);

    // Left
    dfs(image,x-1,y,size);

    // Down
    dfs(image,x,y+1,size);

    // Up
    dfs(image,x,y-1,size);

}

void DFSProcessor::process(QImage &image)
{

    auto start =
        std::chrono::high_resolution_clock::now();


    objects = 0;
    largest = 0;


    int totalSize = 0;


    visited.resize(image.height());


    for(int y=0;y<image.height();y++)
    {
        visited[y].resize(image.width());

        for(int x=0;x<image.width();x++)
        {
            visited[y][x]=false;
        }
    }



    for(int y=0;y<image.height();y++)
    {

        for(int x=0;x<image.width();x++)
        {


            QColor color =
                image.pixelColor(x,y);


            if(color == Qt::white &&
                !visited[y][x])
            {


                int objectSize = 0;


                dfs(image,
                    x,
                    y,
                    objectSize);



                objects++;


                totalSize += objectSize;



                if(objectSize > largest)
                {
                    largest = objectSize;
                }

            }

        }
    }



    if(objects > 0)
        average =
            (double)totalSize / objects;
    else
        average = 0;



    auto end =
        std::chrono::high_resolution_clock::now();



    time =
        std::chrono::duration<double,std::milli>
        (end-start).count();

}

int DFSProcessor::objectCount()
{
    return objects;
}


int DFSProcessor::largestObject()
{
    return largest;
}


double DFSProcessor::averageSize()
{
    return average;
}


double DFSProcessor::processingTime()
{
    return time;
}