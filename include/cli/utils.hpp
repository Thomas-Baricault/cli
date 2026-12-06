/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include "Context.hpp"
#include "Command.hpp"


namespace tbaricault::cli
{

    /**
     * @brief Escape a string for use in a command-line context
     * 
     * @param str String to escape
     * 
     * @return Escaped string
     */
    std::string escape(const std::string& str);

    /**
     * @brief Unescape a previously escaped command-line string
     * 
     * @param str Escaped string to unescape
     * 
     * @return Unescaped string
     */
    std::string unescape(const std::string& str);

    /**
     * @brief Runs a CLI in a context
     * 
     * @param command Entrypoint command
     * @param context Context to run in
     * 
     * @return Error code
     */
    int run(Command command, Context context);

}
