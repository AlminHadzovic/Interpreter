cmake_minimum_required(VERSION 4.0)
project(OOP_CEO_PROJEKAT)

set(CMAKE_CXX_STANDARD 20)

add_executable(OOP_CEO_PROJEKAT main.cpp
        Exceptions.cpp
        Parser.cpp
        Program.cpp
        Reader.cpp
        Commands/EchoCommand.h
        Commands/TimeCommand.h
        Commands/DateCommand.h
        Commands/TouchCommand.h
        Commands/WcCommand.h
        Commands/EchoCommand.cpp
        Commands/DateCommand.cpp
        Commands/TimeCommand.cpp
        Commands/TouchCommand.cpp
        Commands/WcCommand.cpp
        Commands/PromptCommand.h
        Commands/PromptCommand.cpp
        Commands/TruncateCommand.h
        Commands/TruncateCommand.cpp
        Commands/RmCommand.h
        Commands/AllCommands.h
        Commands/RmCommand.cpp
        Commands/BatchCommand.h
        Commands/BatchCommand.cpp
        Redirect.h
        Commands/HeadCommand.h
        Commands/HeadCommand.cpp
        Commands/TrCommand.h
        Commands/TrCommand.cpp
)
