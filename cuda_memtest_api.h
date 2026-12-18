/*
 * Illinois Open Source License
 *
 * University of Illinois/NCSA
 * Open Source License
 *
 * Copyright 2009,    University of Illinois.  All rights reserved.
 *
 * Developed by:
 *
 * Innovative Systems Lab
 * National Center for Supercomputing Applications
 * http://www.ncsa.uiuc.edu/AboutUs/Directorates/ISL.html
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal with
 * the Software without restriction, including without limitation the rights to use,
 * copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the
 * Software, and to permit persons to whom the Software is furnished to do so, subject
 * to the following conditions:
 *
 * * Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimers.
 *
 * * Redistributions in binary form must reproduce the above copyright notice, this list
 * of conditions and the following disclaimers in the documentation and/or other materials
 * provided with the distribution.
 *
 * * Neither the names of the Innovative Systems Lab, the National Center for Supercomputing
 * Applications, nor the names of its contributors may be used to endorse or promote products
 * derived from this Software without specific prior written permission.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
 * PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE CONTRIBUTORS OR COPYRIGHT HOLDERS BE
 * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
 * OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS WITH THE SOFTWARE.
 */

#ifndef CUDA_MEMTEST_API_H
#define CUDA_MEMTEST_API_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Run cuda_memtest with command-line arguments.
 *
 * Arguments follow the same conventions as main(): argc is the number of
 * entries in argv and argv[0] is used as the program name in usage output.
 * Supported options are the same as those of the cuda_memtest executable
 * (see `cuda_memtest --help`).
 *
 * The call blocks until the requested test run finishes. On success it
 * returns 0. The test itself does not report failures through the return
 * value unless --exit_on_error is given, in which case an error terminates
 * the process; otherwise failures are reported on stderr across passes as
 * for the command-line executable.
 *
 * Limitations:
 * - The implementation uses process-global option state and mutates the
 *   built-in test table. Call this function at most once per process, and
 *   not concurrently with other cuda_memtest calls.
 * - Invalid options, missing devices, some runtime errors and --help call
 *   exit() internally instead of returning. The function cannot be used
 *   where process termination is unacceptable.
 */
int cuda_memtest_run(int argc, char** argv);

#ifdef __cplusplus
}
#endif

#endif /* CUDA_MEMTEST_API_H */
