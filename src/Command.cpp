/*
 * Copyright (c) 2026-present Thomas Baricault
 *
 * SPDX-License-Identifier: MIT
 */


#include <ostream>
#include <stdexcept>

#include <tbaricault/str.hpp>

#include "cli/Command.hpp"
#include "cli/Flag.hpp"


namespace tbaricault::cli
{

    Command::ParsingError::ParsingError(const Command& command, std::string message)
        : _command(command)
        , _message(std::move(message))
    {
        return;
    }

    const Command& Command::ParsingError::getCommand() const noexcept
    {
        return this->_command;
    }

    const char* Command::ParsingError::what() const noexcept
    {
        return this->_message.c_str();
    }

    Command::Command(bool useDefaultHelp)
        : Arg::Arg()
        , ShortedArg::ShortedArg()
        , _useDefaultHelp(useDefaultHelp)
    {
        if (!useDefaultHelp)
            return;
        this->add(Flag()
            .setName("help")
            .setShort('h')
            .setDescription("Show help message")
        );
        return;
    }

    Command::Command(const Command& other)
        : Arg::Arg(other)
        , ShortedArg::ShortedArg(other)
        , _parent(nullptr)
        , _callback(other._callback)
        , _data(other._data)
        , _shorts(other._shorts)
        , _subcommands(other._subcommands)
        , _positionals(other._positionals)
        , _optionals(other._optionals)
    {
        for (const auto& [name, arg] : other._args)
            this->_args[name] = (*arg).clone();
        this->_resetSubcommandsParent();
        return;
    }

    Command::Command(Command&& other) noexcept
        : Arg::Arg(std::move(other))
        , ShortedArg::ShortedArg(std::move(other))
        , _parent(other._parent)
        , _callback(other._callback)
        , _data(other._data)
        , _shorts(std::move(other._shorts))
        , _args(std::move(other._args))
        , _subcommands(std::move(other._subcommands))
        , _positionals(std::move(other._positionals))
        , _optionals(std::move(other._optionals))
    {
        other._parent = nullptr;
        other._callback = nullptr;
        other._data = nullptr;
        this->_resetSubcommandsParent();
        return;
    }

    Command& Command::operator=(const Command& other)
    {
        if (&other == this)
            return *this;
        Arg::operator=(other);
        ShortedArg::operator=(other);
        this->_parent = nullptr;
        this->_callback = other._callback;
        this->_data = other._data;
        this->_shorts = other._shorts;
        this->_args.clear();
        for (const auto& [name, arg] : other._args)
            this->_args[name] = (*arg).clone();
        this->_resetSubcommandsParent();
        this->_subcommands = other._subcommands;
        this->_positionals = other._positionals;
        this->_optionals = other._optionals;
        return *this;
    }

    Command& Command::operator=(Command&& other) noexcept
    {
        if (&other == this)
            return *this;
        Arg::operator=(std::move(other));
        ShortedArg::operator=(std::move(other));
        this->_parent = other._parent;
        this->_callback = other._callback;
        this->_data = other._data;
        this->_shorts = std::move(other._shorts);
        this->_args = std::move(other._args);
        this->_resetSubcommandsParent();
        this->_subcommands = std::move(other._subcommands);
        this->_positionals = std::move(other._positionals);
        this->_optionals = std::move(other._optionals);
        other._parent = nullptr;
        other._callback = nullptr;
        other._data = nullptr;
        return *this;
    }

    Command::operator std::string() const
    {
        std::string result = this->_name;
        for (const auto& name : this->_subcommands)
            if (this->_args.at(name)->isInvoked())
                return result + ' ' + static_cast<std::string>(*this->_args.at(name));
        for (const auto& name : this->_positionals)
            if (this->_args.at(name)->isInvoked())
                result += ' ' + static_cast<std::string>(*this->_args.at(name));
        for (const auto& name : this->_optionals)
            if (this->_args.at(name)->isInvoked())
                result += ' ' + static_cast<std::string>(*this->_args.at(name));
        return result;
    }

    bool Command::isUsingDefaultHelp() const noexcept
    {
        return this->_useDefaultHelp;
    }

    std::string Command::getPrefix() const
    {
        std::string result;
        Command* command = this->_parent;
        while (command)
        {
            if (!result.empty())
                result = result + ' ';
            result = command->_name + result;
            command = command->_parent;
        }
        return result;
    }

    std::string Command::getFullPath() const
    {
        return this->_parent
            ? this->getPrefix() + ' ' + this->_name
            : this->_name;
    }

    Command::Callback Command::getCallback() const noexcept
    {
        return this->_callback;
    }

    Command& Command::setCallback(Callback value)
    {
        this->_callback = value;
        return *this;
    }

    void Command::reset() noexcept
    {
        this->_invoked = false;
        for (auto& [_, arg] : this->_args)
            (*arg).reset();
        return;
    }

    Command& Command::parse(Context& context)
    {
        try
        {
            BaseArg::extract(context);
            bool first = true;
            bool ignore = false;
            std::size_t i = 0;
            while (!context.isEnded())
            {
                const std::string& arg = context.getCurrent();
                if (!ignore)
                {
                    if (arg == "-")
                        throw std::runtime_error("missing option name");
                    if (arg == "--")
                    {
                        ignore = true;
                        first = false;
                        continue;
                    }
                    if (arg.starts_with("-"))
                    {
                        first = false;
                        if (arg.starts_with("--"))
                        {
                            std::string s = arg.substr(2);
                            if (!this->_optionals.contains(s))
                                throw std::runtime_error("unknown option '--" + s + "'");
                            this->_args.at(s)->extract(context);
                        }
                        else
                        {
                            context.nextArg();
                            for (char c : arg.substr(1))
                            {
                                if (this->_shorts.contains(c))
                                {
                                    const std::string& name = this->_shorts.at(c);
                                    if (this->_optionals.contains(name))
                                    {
                                        context.previousArg();
                                        this->_args.at(name)->extract(context);
                                        continue;
                                    }
                                }
                                throw std::runtime_error("unknown option '-" + std::string(1, c) + "'");
                            }
                        }
                        if (this->_args.contains("help") && this->getArg<Flag>("help").getValue())
                            return *this;
                        continue;
                    }
                    if (first)
                    {
                        const std::string& name = arg.length() == 1 && this->_shorts.contains(arg[0])
                            ? this->_shorts.at(arg[0])
                            : arg;
                        if (this->_subcommands.contains(name))
                        {
                            context.nextArg();
                            return static_cast<Command*>(this->_args.at(name).get())->parse(context);
                        }
                    }
                }
                if (i == this->_positionals.size())
                    throw std::runtime_error("too many arguments provided");
                this->_args.at(this->_positionals.at(i++))->extract(context);
                first = false;
            }
            for (const auto& [_, arg] : this->_args)
                (*arg).check();
            return *this;
        }
        catch (const ParsingError& e)
        {
            throw e;
        }
        catch (const std::exception& e)
        {
            throw ParsingError(*this, e.what());
        }
    }

    void Command::help(const Context& context)
    {
        std::ostream& out = context.getOut();
        out << "USAGE:" << std::endl << "    " << this->getFullPath();
        for (const auto& name : this->_positionals)
            out << " <" << name << '>';
        if (!this->_optionals.empty())
            out << " [OPTIONS]";
        if (!this->_subcommands.empty())
            out << std::endl << "    " << this->_name << " <SUBCOMMAND>";
        out << std::endl;
        if (!this->_description.empty())
            out << std::endl << std::endl << "DESCRIPTION:" << std::endl << std::endl << tbaricault::str::indent(this->_description, 4) << std::endl;
        if (!this->_subcommands.empty())
        {
            out << std::endl << std::endl << "SUBCOMMANDS:" << std::endl;
            for (const auto& name : this->_subcommands)
            {
                out << std::endl;
                this->_args.at(name)->shortHelp(context);
            }
        }
        if (!this->_positionals.empty())
        {
            out << std::endl << std::endl << "ARGUMENTS:" << std::endl;
            for (const auto& name : this->_positionals)
            {
                out << std::endl;
                this->_args.at(name)->shortHelp(context);
            }
        }
        if (!this->_optionals.empty())
        {
            out << std::endl << std::endl << "OPTIONS:" << std::endl;
            for (const auto& name : this->_optionals)
            {
                out << std::endl;
                this->_args.at(name)->shortHelp(context);
            }
        }
        return;
    }

    void Command::shortHelp(const Context& context) const
    {
        std::ostream& out = context.getOut();
        out << "    " << this->_name;
        if (this->_short)
            out << ", " << this->_short;
        out << std::endl;
        if (!this->_description.empty())
            out << tbaricault::str::indent(this->_description, 8) << std::endl;
        return;
    }

    void Command::_resetSubcommandsParent() noexcept
    {
        for (const auto& name : this->_subcommands)
            static_cast<Command*>(this->_args.at(name).get())->_parent = this;
        return;
    }

}
