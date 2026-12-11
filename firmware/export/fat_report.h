/***************************************************************************
 *             __________               __   ___.
 *   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
 *   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
 *   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
 *   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
 *                     \/            \/     \/    \/            \/
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This software is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY
 * KIND, either express or implied.
 *
 ****************************************************************************/
#ifndef _FAT_REPORT_H_
#define _FAT_REPORT_H_

#include <stdbool.h>
#include "config.h"

enum fat_report_what
{
    FAT_REPORT_READ,        /* a = sector, b = error */
    FAT_REPORT_DIRENTRIES,  /* a = directory's first cluster, b = entry */
};

struct fat_report
{
    long          tick;
    int           what;
    unsigned long a;
    long          b;
};

#if (CONFIG_PLATFORM & PLATFORM_NATIVE) || defined(HOSTED_USES_STORAGEAPI)
/* Filesystem failures nobody returns to a caller who could say so, held
   until the app layer takes them for a log (fat_report.c). Safe to call with
   the disk cache locked: it only stores. */
void fat_report(int what, unsigned long a, long b);
/* The oldest held; with the last, how many found no room after them */
bool fat_report_take(struct fat_report *r, unsigned int *dropped);
#else
/* The simulator writes through the host's filesystem */
static inline bool fat_report_take(struct fat_report *r,
                                   unsigned int *dropped)
{ (void)r; (void)dropped; return false; }
#endif

#endif /* _FAT_REPORT_H_ */
