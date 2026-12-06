/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#pragma once


#include "ValueArg.hpp"


namespace tbaricault::cli
{

    /**
     * @brief Abstract base class adding a default value to derived
     * 
     * @tparam This Concrete derived type
     * @tparam T Value type
     */
    template<typename This, typename T>
    class DefaultedArg
        : public ValueArg<This, T>
    {

        public:

            /**
             * @brief Default constructor
             */
            DefaultedArg() noexcept = default;

            /**
             * @brief Copy constructor
             * 
             * @param other Argument to copy
             */
            DefaultedArg(const DefaultedArg& other) = default;

            /**
             * @brief Move constructor
             * 
             * @param other Argument to move
             */
            DefaultedArg(DefaultedArg&& other) noexcept = default;

            /**
             * @brief Destructor
             */
            virtual ~DefaultedArg() noexcept = default;

            /**
             * @brief Copy assignment operator
             * 
             * @param other Argument to copy
             * 
             * @return Reference to this argument
             */
            DefaultedArg& operator=(const DefaultedArg& other) = default;

            /**
             * @brief Move assignment operator
             * 
             * @param other Argument to move
             * 
             * @return Reference to this argument
             */
            DefaultedArg& operator=(DefaultedArg&& other) noexcept = default;

            /**
             * @brief Returns the argument value
             * 
             * @return Argument value
             */
            virtual const T& getValue() const noexcept override;

            /**
             * @brief Sets the argument default value
             * 
             * @param value Argument default value
             * 
             * @return Reference to this argument
             */
            This& setDefault(T value = T{}) noexcept;

            /**
             * @brief Check whether the argument was correctly extracted
             * 
             * @throws std::runtime_error If extraction contains errors
             */
            virtual void check() const override;


        protected:

            /**
             * @brief Whether the argument has a default value
             */
            bool _defaulted = false;

            /**
             * @brief Argument default value
             */
            T _default = T{};

    };

}


#include "DefaultedArg.tpp"
