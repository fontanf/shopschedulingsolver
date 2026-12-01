#pragma once

#include "shopschedulingsolver/algorithm_formatter.hpp"

namespace shopschedulingsolver
{

struct TreeSearchPfssParameters: Parameters
{
    Counter minimum_size_of_the_queue = 1;
    Counter maximum_size_of_the_queue = 100000000;

    virtual int format_width() const override { return 37; }

    virtual void format(std::ostream& os) const override
    {
        Parameters::format(os);
        int width = format_width();
        //os
        //    << std::setw(width) << std::left << "Max. # of iterations: " << maximum_number_of_iterations << std::endl
        //    << std::setw(width) << std::left << "Max. # of iterations without impr.:  " << maximum_number_of_iterations_without_improvement << std::endl
        //    ;
    }

    virtual nlohmann::json to_json() const override
    {
        nlohmann::json json = Parameters::to_json();
        //json.merge_patch({
        //        {"MaximumNumberOfIterations", maximum_number_of_iterations},
        //        {"MaximumNumberOfIterationsWithoutImprovement", maximum_number_of_iterations_without_improvement},
        //        });
        return json;
    }
};

struct TreeSearchPfssOutput: Output
{
    TreeSearchPfssOutput(
            const Instance& instance):
        Output(instance) { }

    /**
     * Size of the queue of the last beam search started by the iterative beam
     * search, i.e. the largest queue size reached.
     */
    Counter maximum_size_of_the_queue = 0;

    virtual int format_width() const override { return 31; }

    virtual void format(std::ostream& os) const override
    {
        Output::format(os);
        int width = format_width();
        os
            << std::setw(width) << std::left << "Maximum size of the queue: " << maximum_size_of_the_queue << std::endl
            ;
    }

    virtual nlohmann::json to_json() const override
    {
        nlohmann::json json = Output::to_json();
        json.merge_patch({
                {"MaximumSizeOfTheQueue", this->maximum_size_of_the_queue},
                });
        return json;
    }
};

const TreeSearchPfssOutput tree_search_pfss(
        const Instance& instance,
        const TreeSearchPfssParameters& parameters = {});

}
