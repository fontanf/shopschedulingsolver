#pragma once

#include "shopschedulingsolver/algorithm_formatter.hpp"

namespace shopschedulingsolver
{

struct TreeSearchPfssMakespanOutput: Output
{
    TreeSearchPfssMakespanOutput(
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

const TreeSearchPfssMakespanOutput tree_search_pfss_makespan(
        const Instance& instance,
        const Parameters& parameters = {});

}
