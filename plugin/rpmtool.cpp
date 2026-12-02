/*
 * Copyright (c) 2026 Peter G. (nephros)
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "rpmtool.h"

#include <QDate>
#include <QDir>
#include <QFileInfo>
#include <QTemporaryFile>
#include <QStandardPaths>
#include <QDebug>

#include <rpm/rpmbuild.h>
#include <rpm/rpmspec.h>

#include <PackageKit/Daemon>
#include <PackageKit/Transaction>

#ifndef JOURNALD_DROPIN_PATH_SYSTEM
#include "logconfighelper.h"
#endif

namespace {
using namespace PackageKit;

inline
static void onSideloadDone(const QString &file)
{
    qDebug() << "SL: finished. Trying to clean up.";
    QFile f(file);
    f.remove();
    QDir().rmpath(QFileInfo(f).absolutePath());
}

static void sideload(const QString &file)
{
    //qDebug() << "SL: Trying to install" << file;
    if (!QFile::exists(file)) {
        qWarning() << "SL: Couldn't find the file to install!";
        return;
    }
    Transaction::TransactionFlags flags = Transaction::TransactionFlagOnlyTrusted
                                        | Transaction::TransactionFlagAllowReinstall
                                        | Transaction::TransactionFlagAllowDowngrade;

    Transaction *t = Daemon::installFile(file, flags);
    QObject::connect(t, &Transaction::statusChanged,
                     [=]() {
                         qDebug() << "PackageKit: " << t->status();
                         if (t->status() == Transaction::StatusFinished) { //clean up
                             onSideloadDone(file);
                         }
                     });
    QObject::connect(t, &Transaction::errorCode,
                     [=](Transaction::Error error, const QString &details)
                     {
                         qDebug() << "PackageKit error " << (int) error <<":" << details;
                         onSideloadDone(file);
                     });
}

} //namespace

bool RpmTool::createLogConfigPackage(const QString &file)
{
    static const QString target(QString::fromLatin1(JOURNALD_DROPIN_PATH_SYSTEM) + "/" + QString::fromLatin1(JOURNALD_DROPIN_NAME));
    static const QString ghost(QString::fromLatin1(JOURNALD_DROPIN_PATH_RUNTIME) + "/" + QString::fromLatin1(JOURNALD_DROPIN_NAME));

    static const QString name("sailfish-settings-labs-journald-config");
    static const QString version("1.0");
    const QString release(QDate::currentDate().toString(Qt::ISODate).remove("-"));
    const QString rpmfile(QStringLiteral("%1-%2-%3.noarch.rpm").arg(name).arg(version).arg(release));

    static const QStringList specTemplate = {
        "Name:           %1",
        "Version:        %2",
        "Release:        %3",
        "Summary:        Systemd Journal config drop-in",
        "License:        BSD-3-Clause",
        "BuildArch:      noarch",
        "Depends:        sailfish-settings-labs-journald",
        "Requires(post): systemd",
        "Requires(postun): systemd",
        "%description",
        "Journald configuration from Sailfish Settings Labs",
        "%install",
        "%{__install} -Dpm644 %4 %{buildroot}%5",
        "%postun",
        "%systemd_postun_with_restart systemd-journald.service",
        "%files",
        "%5",
        "%ghost %6",
        "%changelog"
    };
    QString specText = specTemplate.join("\n").arg(name).arg(version).arg(release)
                                              .arg(file)    // source file path
                                              .arg(target)  // destination file path
                                              .arg(ghost);  // runtime destination file

    QTemporaryFile specfile(QDir::tempPath() + QDir::separator() + "jsl-rpmbuild-XXXXXX.spec");

    // open the file so it is actually created:
    if (!specfile.open()) {
        qWarning() << "RT: Could not open file:" << specfile.fileName() << specfile.errorString();
        return false;
    }

    QString basedir(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) + QDir::separator() + "jsl-rpmbuild");
    const QString topdir = QStringLiteral("_topdir %1").arg(basedir);
    const QString rpmdir = QStringLiteral("_rpmdir %1").arg(basedir);
    const QString blddir = QStringLiteral("_builddir %1/BUILD").arg(basedir);
    QDir().mkpath(QStringLiteral("%1/BUILD").arg(basedir));

    qDebug() << "RT: Trying to build rpm from spec:" << specfile.fileName() << "\n"
             //<< qPrintable(specText) << "\n"
             << "Build env:\n"
             << "\trpm " << topdir << "\n"
             << "\trpm " << rpmdir << "\n";


    if (!specfile.write(specText.toUtf8())) {
        qWarning() << "RT: Could not write to file:" << specfile.fileName() << specfile.errorString();
        return false;
    }
    specfile.close();
    qDebug() << "RT: Wrote file:" << specfile.fileName();

    rpmReadConfigFiles("/usr/lib/rpm/rpmrc", nullptr);

    if (rpmDefineMacro(nullptr, topdir.toUtf8().constData(), RMIL_CMDLINE) != 0) {
        qWarning() << "RT: Failed to define RPM macro";
    }

    if (rpmDefineMacro(nullptr, rpmdir.toUtf8().constData(), RMIL_CMDLINE) != 0) {
        qWarning() << "RT: Failed to define RPM macro";
    }

    if (rpmDefineMacro(nullptr, builddir.toUtf8().constData(), RMIL_CMDLINE) != 0) {
        qWarning() << "RT: Failed to define RPM macro";
    }

    rpmBuildArguments_s args{};
    args.pkgFlags = RPMBUILD_PKG_NONE;
    args.buildAmount = static_cast<rpmBuildFlags>(
        //RPMBUILD_PREP |
        //RPMBUILD_BUILD |
        RPMBUILD_INSTALL |
        RPMBUILD_FILECHECK |
        RPMBUILD_PACKAGEBINARY |
        RPMBUILD_RMSOURCE |
        RPMBUILD_RMBUILD
    );

    rpmSpec spec = rpmSpecParse(specfile.fileName().toUtf8().constData(),
                                RPMSPEC_NONE,
                                nullptr);

    rpmts ts = rpmtsCreate();

    int rc = rpmSpecBuild(ts, spec, &args);
    if (rc == 0) {
        qDebug() << "RT: Successfully built RPM";
        sideload(basedir + "/noarch/" + rpmfile);
    } else {
        qWarning() << "RT: Failed build RPM.";
        qDebug()   << "Full spec file:\n" << rpmSpecGetSection(spec, RPMBUILD_NONE);
    }
    rpmSpecFree(spec);
    rpmtsFree(ts);
    rpmFreeRpmrc();
    return rc == 0;
}
