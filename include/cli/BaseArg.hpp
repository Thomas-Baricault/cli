/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include <memory>
#include <string>

#include "Context.hpp"


namespace tbaricault::cli
{

    /**
     * @brief Abstract base class representing a CLI argument
     */
    class BaseArg
    {

        public:

            /**
             * @brief Default constructor
             */
            BaseArg() noexcept = default;

            /**
             * @brief Copy constructor
             * 
             * @param other Argument to copy
             */
            BaseArg(const BaseArg& other) noexcept = default;

            /**
             * @brief Move constructor
             * 
             * @param other Argument to move
             */
            BaseArg(BaseArg&& other) noexcept = default;

            /**
             * @brief Destructor
             */
            virtual ~BaseArg() noexcept = default;

            /**
             * @brief Copy assignment operator
             * 
             * @param other Argument to copy
             * 
             * @return Reference to this argument
             */
            BaseArg& operator=(const BaseArg& other) noexcept = default;

            /**
             * @brief Move assignment operator
             * 
             * @param other Argument to move
             * 
             * @return Reference to this argument
             */
            BaseArg& operator=(BaseArg&& other) noexcept = default;

            /**
             * @brief Returns the command line representation of the argument
             */
            virtual operator std::string() const = 0;

            /**
             * @brief Constructs a deep copy of the argument
             * 
             * @return Pointer to the copy
             */
            virtual std::unique_ptr<BaseArg> clone() const = 0;

            /**
             * @brief Returns whether the argument is invoked
             * 
             * @return `true` if invoked, `false` otherwise
             */
            bool isInvoked() const noexcept;

            /**
             * @brief Returns whether the argument is repeatable
             * 
             * @return `true` if repeatable, `false` otherwise
             */
            bool isRepeatable() const noexcept;

            /**
             * @brief Returns the argument name
             * 
             * @return Name
             */
            const std::string& getName() const noexcept;

            /**
             * @brief Returns the argument description
             * 
             * @return Description
             */
            const std::string& getDescription() const noexcept;

            /**
             * @brief Reset the argument
             */
            virtual void reset() noexcept = 0;

            /**
             * @brief Parse and extract arg from context
             * 
             * @param context Context to parse
             * 
             * @throws std::runtime_error If parsing failed
             */
            virtual void extract(Context& context);

            /**
             * @brief Check whether the argument was correctly extracted
             * 
             * @throws std::runtime_error If extraction contains errors
             */
            virtual void check() const;

            /**
             * @brief Prints the argument short help
             * 
             * @param context Context to print in
             */
            virtual void shortHelp(const Context& context) const = 0;


        protected:

            /**
             * @brief Whether the argument was invoked
             */
            bool _invoked = false;

            /**
             * @brief Whether the argument is repeatable
             */
            bool _repeatable = false;

            /**
             * @brief Argument name
             */
            std::string _name;

            /**
             * @brief Argument description
             */
            std::string _description;

    };

}
