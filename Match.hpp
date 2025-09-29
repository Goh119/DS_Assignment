#pragma once
#ifndef MATCH_HPP
#define MATCH_HPP

#include "JobArray.hpp" // Job struct declaration required by JobMatch
// NOTE: JobArray.hpp must NOT include Match.hpp (avoid circular). We will include Match.hpp
// in files that need both Job and JobMatch (main, JobArray.cpp already references JobMatch via header updates).

struct JobMatch {
    Job job;
    int score;
};

#endif // MATCH_HPP