#ifndef DATASET_GENERATOR_H
#define DATASET_GENERATOR_H

#include <string>

class DatasetGenerator
{
public:
    static bool generate(
        int locations,
        int roads,
        const std::string& filename = "generated_roads.txt"
    );
};

#endif