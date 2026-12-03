/**
 * @brief Test commands for interactive shell
 * @file tests.c
 * 
 * Adds testing commands and operations that allow testing functions/capabilities
 * of the Term, Shell, and Command Processor that don't modify the core components.
 * 
 * A main/framework should initialize the module and start it.
 * 
 * Copyright 2026 AESilky
 * SPDX-License-Identifier: MIT License
 */

#include "tests.h"

#include "cmd.h"
#include "shell.h"
#include "util.h"

#include "pico.h"
#include <stdbool.h>

static bool _modinit_called;

static int _more_line;
static int _more_line_limit;

// Declarations

// Internal Methods

static int _more_tst_cont(cmd_more_op_t more_op) {
    int limit = 10;
    if (more_op == CMD_MORE_CANCEL) {
        _more_line = _more_line_limit;
    }
    if (more_op == CMD_MORE_LINE) {
        limit = 1;
    }
    for (int i = 0; i < limit && _more_line < _more_line_limit; i++) {
        shell_printf("Line %d\n", _more_line);
        _more_line++;
    }

    // Only requirement for the return value is 0:Done, >0:More, <0:Error
    return _more_line_limit - _more_line;
}

static int _exec_more_tst(int argc, char** argv, const char* unparsed) {
    _more_line_limit = 100;
    _more_line = 1;
    for (int i = 0; i < 10; i++) {
        shell_printf("Line %d\n", _more_line);
        _more_line++;
    }

    return CMD_RV_ENBL_MORE;
}

static int _exec_perr_tst(int argc, char** argv, const char* unparsed) {
    shell_printf("A normal line.\n");
    argv++;argc--; // Move past command
    shell_printferr("ERROR:\n");
    while (argc--) {
        shell_printferr(" E:%s\n", *argv);
        shell_printf(" N:%s\n", *argv++);
    }
    shell_printf("Another normal line.\n");

    return -1;
}

static int _exec_prompten_tst(int argc, char** argv, const char* unparsed) {
    argv++;argc--; // Move past command
    bool wen = shell_prompt_en(true);
    bool en = wen;
    if (argc > 0) {
        bool success;
        en = (int_from_str(*argv, &success) != 0);
    }
    shell_printf("Prompt enable was: %d  now: %d\n", wen, en);
    shell_prompt_en(en);
    shell_prompt_again();

    return 0;
}

// Command Handler Entries

static const cmd_handler_exm_entry_t _tst_more_entry = {
    {
    _exec_more_tst,
    8,
    "tst_more",
    "[line_count]",
    "Test MORE with many lines of output. Default is 100 lines."
    },
    _more_tst_cont
};

static const cmd_handler_entry_t _tst_perr_entry = {
    _exec_perr_tst,
    8,
    "tst_perr",
    "[stuff]...",
    "Test printing 'stuff' as an error and normal."
};

static const cmd_handler_entry_t _tst_prompten_entry = {
    _exec_prompten_tst,
    10,
    "tst_prompt",
    "[0|1]",
    "Enable or disable the prompt."
};


void tests_start() {
    // Nothing needed here.
}

void tests_modinit() {
    if (_modinit_called) {
        panic("!!! shell_modinit already called. !!!");
    }
    _modinit_called = true;

    cmd_register(CMD_HNDLR_ENT_P(_tst_more_entry));     // Test MORE
    cmd_register(&_tst_perr_entry);                     // Test shell_printferr
    cmd_register(&_tst_prompten_entry);                 // Enable/disable the prompt
}