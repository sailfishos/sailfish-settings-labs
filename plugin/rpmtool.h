/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include <QString>

class RpmTool
{
    RpmTool();
    ~RpmTool();
public:
    static bool createLogConfigPackage(const QString &file);
};

