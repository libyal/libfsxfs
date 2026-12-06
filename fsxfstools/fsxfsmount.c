/*
 * Mounts a X File System (XFS) volume.
 *
 * Copyright (C) 2020-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsxfstools_getopt.h"
#include "fsxfstools_i18n.h"
#include "fsxfstools_libcerror.h"
#include "fsxfstools_libclocale.h"
#include "fsxfstools_libcnotify.h"
#include "fsxfstools_libfsxfs.h"
#include "fsxfstools_output.h"
#include "fsxfstools_signal.h"
#include "fsxfstools_unused.h"
#include "mount_dokan.h"
#include "mount_fuse.h"
#include "mount_handle.h"

mount_handle_t *fsxfsmount_mount_handle = NULL;
int fsxfsmount_abort                    = 0;

/* Signal handler for fsxfsmount
 */
void fsxfsmount_signal_handler(
      fsxfstools_signal_t signal FSXFSTOOLS_ATTRIBUTE_UNUSED )
{
	libcerror_error_t *error = NULL;
	static char *function    = "fsxfsmount_signal_handler";

	FSXFSTOOLS_UNREFERENCED_PARAMETER( signal )

	fsxfsmount_abort = 1;

	if( fsxfsmount_mount_handle != NULL )
	{
		if( mount_handle_signal_abort(
		     fsxfsmount_mount_handle,
		     &error ) != 1 )
		{
			libcnotify_printf(
			 "%s: unable to signal mount handle to abort.\n",
			 function );

			libcnotify_print_error_backtrace(
			 error );
			libcerror_error_free(
			 &error );
		}
	}
	/* Force stdin to close otherwise any function reading it will remain blocked
	 */
#if defined( WINAPI ) && !defined( __CYGWIN__ )
	if( _close(
	     0 ) != 0 )
#else
	if( close(
	     0 ) != 0 )
#endif
	{
		libcnotify_printf(
		 "%s: unable to close stdin.\n",
		 function );
	}
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain( int argc, wchar_t * const argv[] )
#else
int main( int argc, char * const argv[] )
#endif
{
	const char *description = \
		"Use fsxfsmount to mount a X File System (XFS) volume.";

	fsxfstools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'o', "offset", "specify the volume offset in bytes" },
		{ 'v', NULL, "verbose output to stderr, while fsxfsmount will remain running in the foreground" },
		{ 'V', NULL, "print version" },
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
		{ 'X', "extended_options", "extended options to pass to sub system" },
#endif
		{ 0, "volume", "a X File System (XFS) volume" },
		{ 0, "mount_point", "the directory to serve as mount point" },
	};
	system_character_t options_string[ 32 ];

	libfsxfs_error_t *error                     = NULL;
	system_character_t *option_offset           = NULL;
	system_character_t *source                  = NULL;
	char *program                               = "fsxfsmount";
	system_integer_t option                     = 0;
	int number_of_options                       = (int) ( sizeof( options ) / sizeof( fsxfstools_option_t ) );
	int verbose                                 = 0;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) || defined( HAVE_LIBDOKAN )
	system_character_t *mount_point             = NULL;
	int result                                  = 0;
#endif

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	struct fuse_operations fsxfsmount_fuse_operations;

	system_character_t *option_extended_options = NULL;

#if defined( HAVE_LIBFUSE3 )
	/* Need to set this to 1 even if there no arguments, otherwise this causes
	 * fuse: empty argv passed to fuse_session_new()
	 */
	char *fuse_argv[ 2 ]                        = { program, NULL };
	struct fuse_args fsxfsmount_fuse_arguments  = FUSE_ARGS_INIT(1, fuse_argv);
#else
	struct fuse_args fsxfsmount_fuse_arguments  = FUSE_ARGS_INIT(0, NULL);
	struct fuse_chan *fsxfsmount_fuse_channel   = NULL;
#endif
	struct fuse *fsxfsmount_fuse_handle         = NULL;

#elif defined( HAVE_LIBDOKAN )
	DOKAN_OPERATIONS fsxfsmount_dokan_operations;
	DOKAN_OPTIONS fsxfsmount_dokan_options;
#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

#if defined( __MINGW32__ ) && defined( HAVE_MINGW_BINMODE )
	_setmode( _fileno( stdout ), _O_BINARY );
	_setmode( _fileno( stderr ), _O_BINARY );
#endif

	libcnotify_stream_set(
	 stderr,
	 NULL );
	libcnotify_verbose_set(
	 1 );

	if( libclocale_initialize(
	     "fsxfstools",
	     &error ) != 1 )
	{
		fprintf(
		 stderr,
		 "Unable to initialize locale values.\n" );

		goto on_error;
	}
	if( fsxfstools_output_initialize(
	     _IONBF,
	     &error ) != 1 )
	{
		fprintf(
		 stderr,
		 "Unable to initialize output settings.\n" );

		goto on_error;
	}
	fsxfstools_output_version_fprint(
	 stdout,
	 program );

	if( fsxfstools_getopt_get_options_string(
	     options,
	     number_of_options,
	     options_string,
	     32 ) != 1 )
	{
		fprintf(
		 stderr,
		 "Unable to determine options string.\n" );

		goto on_error;
	}
	while( ( option = fsxfstools_getopt(
	                   argc,
	                   argv,
	                   options_string ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM "\n",
				 argv[ optind - 1 ] );

				fsxfstools_getopt_usage_fprint(
				 stdout,
				 program,
				 description,
				 options,
				 number_of_options );

				return( EXIT_FAILURE );

			case (system_integer_t) 'h':
				fsxfstools_getopt_usage_fprint(
				 stdout,
				 program,
				 description,
				 options,
				 number_of_options );

				return( EXIT_SUCCESS );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;

			case (system_integer_t) 'v':
				verbose = 1;

				break;

			case (system_integer_t) 'V':
				fsxfstools_output_copyright_fprint(
				 stdout );

				return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
			case (system_integer_t) 'X':
				option_extended_options = optarg;

				break;
#endif
		}
	}
	if( optind == argc )
	{
		fprintf(
		 stderr,
		 "Missing source volume.\n" );

		fsxfstools_getopt_usage_fprint(
		 stdout,
		 program,
		 description,
		 options,
		 number_of_options );

		return( EXIT_FAILURE );
	}
	source = argv[ optind++ ];

	if( optind == argc )
	{
		fprintf(
		 stderr,
		 "Missing mount point.\n" );

		fsxfstools_getopt_usage_fprint(
		 stdout,
		 program,
		 description,
		 options,
		 number_of_options );

		return( EXIT_FAILURE );
	}
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) || defined( HAVE_LIBDOKAN )
	mount_point = argv[ optind ];
#endif
	libcnotify_verbose_set(
	 verbose );
	libfsxfs_notify_set_stream(
	 stderr,
	 NULL );
	libfsxfs_notify_set_verbose(
	 verbose );

	if( mount_handle_initialize(
	     &fsxfsmount_mount_handle,
	     &error ) != 1 )
	{
		fprintf(
		 stderr,
		 "Unable to initialize mount handle.\n" );

		goto on_error;
	}
	if( option_offset != NULL )
	{
		if( mount_handle_set_offset(
		     fsxfsmount_mount_handle,
		     option_offset,
		     &error ) != 1 )
		{
			fprintf(
			 stderr,
			 "Unable to set volume offset.\n" );

			goto on_error;
		}
	}
	if( mount_handle_open(
	     fsxfsmount_mount_handle,
	     source,
	     &error ) != 1 )
	{
		fprintf(
		 stderr,
		 "Unable to open source volume\n" );

		goto on_error;
	}
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	if( option_extended_options != NULL )
	{
#if defined( HAVE_LIBFUSE3 )
		/* fuse_opt_add_arg: Assertion `!args->argv || args->allocated' failed.
		 */
		fsxfsmount_fuse_arguments.argc = 0;
		fsxfsmount_fuse_arguments.argv = NULL;
#endif
		/* This argument is required but ignored
		 */
		if( fuse_opt_add_arg(
		     &fsxfsmount_fuse_arguments,
		     "" ) != 0 )
		{
			fprintf(
			 stderr,
			 "Unable add fuse arguments.\n" );

			goto on_error;
		}
		if( fuse_opt_add_arg(
		     &fsxfsmount_fuse_arguments,
		     "-o" ) != 0 )
		{
			fprintf(
			 stderr,
			 "Unable add fuse arguments.\n" );

			goto on_error;
		}
		if( fuse_opt_add_arg(
		     &fsxfsmount_fuse_arguments,
		     option_extended_options ) != 0 )
		{
			fprintf(
			 stderr,
			 "Unable add fuse arguments.\n" );

			goto on_error;
		}
	}
	if( memory_set(
	     &fsxfsmount_fuse_operations,
	     0,
	     sizeof( struct fuse_operations ) ) == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to clear fuse operations.\n" );

		goto on_error;
	}
	fsxfsmount_fuse_operations.open       = &mount_fuse_open;
	fsxfsmount_fuse_operations.read       = &mount_fuse_read;
	fsxfsmount_fuse_operations.release    = &mount_fuse_release;
	fsxfsmount_fuse_operations.getxattr   = &mount_fuse_getxattr;
	fsxfsmount_fuse_operations.listxattr  = &mount_fuse_listxattr;
	fsxfsmount_fuse_operations.opendir    = &mount_fuse_opendir;
	fsxfsmount_fuse_operations.readdir    = &mount_fuse_readdir;
	fsxfsmount_fuse_operations.releasedir = &mount_fuse_releasedir;
	fsxfsmount_fuse_operations.getattr    = &mount_fuse_getattr;
	fsxfsmount_fuse_operations.readlink   = &mount_fuse_readlink;
	fsxfsmount_fuse_operations.destroy    = &mount_fuse_destroy;

#if defined( HAVE_LIBFUSE3 )
	fsxfsmount_fuse_handle = fuse_new(
	                          &fsxfsmount_fuse_arguments,
	                          &fsxfsmount_fuse_operations,
	                          sizeof( struct fuse_operations ),
	                          fsxfsmount_mount_handle );

	if( fsxfsmount_fuse_handle == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to create fuse handle.\n" );

		goto on_error;
	}
	result = fuse_mount(
	          fsxfsmount_fuse_handle,
	          mount_point );

	if( result != 0 )
	{
		fprintf(
		 stderr,
		 "Unable to fuse mount file system.\n" );

		goto on_error;
	}
#else
	fsxfsmount_fuse_channel = fuse_mount(
	                           mount_point,
	                           &fsxfsmount_fuse_arguments );

	if( fsxfsmount_fuse_channel == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to create fuse channel.\n" );

		goto on_error;
	}
	fsxfsmount_fuse_handle = fuse_new(
	                          fsxfsmount_fuse_channel,
	                          &fsxfsmount_fuse_arguments,
	                          &fsxfsmount_fuse_operations,
	                          sizeof( struct fuse_operations ),
	                          fsxfsmount_mount_handle );

	if( fsxfsmount_fuse_handle == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to create fuse handle.\n" );

		goto on_error;
	}
#endif /* defined( HAVE_LIBFUSE3 ) */

	if( verbose == 0 )
	{
		if( fuse_daemonize(
		     0 ) != 0 )
		{
			fprintf(
			 stderr,
			 "Unable to daemonize fuse.\n" );

			goto on_error;
		}
	}
	result = fuse_loop(
	          fsxfsmount_fuse_handle );

	if( result != 0 )
	{
		fprintf(
		 stderr,
		 "Unable to run fuse loop.\n" );

		goto on_error;
	}
#if defined( HAVE_LIBFUSE3 )
	fuse_unmount(
	 fsxfsmount_fuse_handle );
#else
	fuse_unmount(
	 mount_point,
	 fsxfsmount_fuse_channel );
#endif
	fuse_destroy(
	 fsxfsmount_fuse_handle );

	fuse_opt_free_args(
	 &fsxfsmount_fuse_arguments );

	return( EXIT_SUCCESS );

#elif defined( HAVE_LIBDOKAN )
	if( memory_set(
	     &fsxfsmount_dokan_operations,
	     0,
	     sizeof( DOKAN_OPERATIONS ) ) == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to clear dokan operations.\n" );

		goto on_error;
	}
	if( memory_set(
	     &fsxfsmount_dokan_options,
	     0,
	     sizeof( DOKAN_OPTIONS ) ) == NULL )
	{
		fprintf(
		 stderr,
		 "Unable to clear dokan options.\n" );

		goto on_error;
	}
	fsxfsmount_dokan_options.Version    = DOKAN_VERSION;
	fsxfsmount_dokan_options.MountPoint = mount_point;

#if DOKAN_MINIMUM_COMPATIBLE_VERSION >= 200
	fsxfsmount_dokan_options.SingleThread = TRUE;
#else
	fsxfsmount_dokan_options.ThreadCount  = 0;
#endif
	if( verbose != 0 )
	{
		fsxfsmount_dokan_options.Options |= DOKAN_OPTION_STDERR;
#if defined( HAVE_DEBUG_OUTPUT )
		fsxfsmount_dokan_options.Options |= DOKAN_OPTION_DEBUG;
#endif
	}
/* This will only affect the drive properties
	fsxfsmount_dokan_options.Options |= DOKAN_OPTION_REMOVABLE;
*/

#if ( DOKAN_VERSION >= 600 ) && ( DOKAN_VERSION < 800 )
	fsxfsmount_dokan_options.Options |= DOKAN_OPTION_KEEP_ALIVE;

	fsxfsmount_dokan_operations.CreateFile           = &mount_dokan_CreateFile;
	fsxfsmount_dokan_operations.OpenDirectory        = &mount_dokan_OpenDirectory;
	fsxfsmount_dokan_operations.CreateDirectory      = NULL;
	fsxfsmount_dokan_operations.Cleanup              = NULL;
	fsxfsmount_dokan_operations.CloseFile            = &mount_dokan_CloseFile;
	fsxfsmount_dokan_operations.ReadFile             = &mount_dokan_ReadFile;
	fsxfsmount_dokan_operations.WriteFile            = NULL;
	fsxfsmount_dokan_operations.FlushFileBuffers     = NULL;
	fsxfsmount_dokan_operations.GetFileInformation   = &mount_dokan_GetFileInformation;
	fsxfsmount_dokan_operations.FindFiles            = &mount_dokan_FindFiles;
	fsxfsmount_dokan_operations.FindFilesWithPattern = NULL;
	fsxfsmount_dokan_operations.SetFileAttributes    = NULL;
	fsxfsmount_dokan_operations.SetFileTime          = NULL;
	fsxfsmount_dokan_operations.DeleteFile           = NULL;
	fsxfsmount_dokan_operations.DeleteDirectory      = NULL;
	fsxfsmount_dokan_operations.MoveFile             = NULL;
	fsxfsmount_dokan_operations.SetEndOfFile         = NULL;
	fsxfsmount_dokan_operations.SetAllocationSize    = NULL;
	fsxfsmount_dokan_operations.LockFile             = NULL;
	fsxfsmount_dokan_operations.UnlockFile           = NULL;
	fsxfsmount_dokan_operations.GetFileSecurity      = NULL;
	fsxfsmount_dokan_operations.SetFileSecurity      = NULL;
	fsxfsmount_dokan_operations.GetDiskFreeSpace     = NULL;
	fsxfsmount_dokan_operations.GetVolumeInformation = &mount_dokan_GetVolumeInformation;
	fsxfsmount_dokan_operations.Unmount              = &mount_dokan_Unmount;

#else
	fsxfsmount_dokan_operations.ZwCreateFile         = &mount_dokan_ZwCreateFile;
	fsxfsmount_dokan_operations.Cleanup              = NULL;
	fsxfsmount_dokan_operations.CloseFile            = &mount_dokan_CloseFile;
	fsxfsmount_dokan_operations.ReadFile             = &mount_dokan_ReadFile;
	fsxfsmount_dokan_operations.WriteFile            = NULL;
	fsxfsmount_dokan_operations.FlushFileBuffers     = NULL;
	fsxfsmount_dokan_operations.GetFileInformation   = &mount_dokan_GetFileInformation;
	fsxfsmount_dokan_operations.FindFiles            = &mount_dokan_FindFiles;
	fsxfsmount_dokan_operations.FindFilesWithPattern = NULL;
	fsxfsmount_dokan_operations.SetFileAttributes    = NULL;
	fsxfsmount_dokan_operations.SetFileTime          = NULL;
	fsxfsmount_dokan_operations.DeleteFile           = NULL;
	fsxfsmount_dokan_operations.DeleteDirectory      = NULL;
	fsxfsmount_dokan_operations.MoveFile             = NULL;
	fsxfsmount_dokan_operations.SetEndOfFile         = NULL;
	fsxfsmount_dokan_operations.SetAllocationSize    = NULL;
	fsxfsmount_dokan_operations.LockFile             = NULL;
	fsxfsmount_dokan_operations.UnlockFile           = NULL;
	fsxfsmount_dokan_operations.GetFileSecurity      = NULL;
	fsxfsmount_dokan_operations.SetFileSecurity      = NULL;
	fsxfsmount_dokan_operations.GetDiskFreeSpace     = NULL;
	fsxfsmount_dokan_operations.GetVolumeInformation = &mount_dokan_GetVolumeInformation;
	fsxfsmount_dokan_operations.Unmounted            = NULL;
	fsxfsmount_dokan_operations.FindStreams          = NULL;
	fsxfsmount_dokan_operations.Mounted              = NULL;

#endif /* ( DOKAN_VERSION >= 600 ) && ( DOKAN_VERSION < 800 ) */

#if DOKAN_MINIMUM_COMPATIBLE_VERSION >= 200
	DokanInit();
#endif
	result = DokanMain(
	          &fsxfsmount_dokan_options,
	          &fsxfsmount_dokan_operations );

#if DOKAN_MINIMUM_COMPATIBLE_VERSION >= 200
	DokanShutdown();
#endif
	switch( result )
	{
		case DOKAN_SUCCESS:
			break;

		case DOKAN_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: generic error\n" );
			break;

		case DOKAN_DRIVE_LETTER_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: bad drive letter\n" );
			break;

		case DOKAN_DRIVER_INSTALL_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: unable to load driver\n" );
			break;

		case DOKAN_START_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: driver error\n" );
			break;

		case DOKAN_MOUNT_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: unable to assign drive letter\n" );
			break;

		case DOKAN_MOUNT_POINT_ERROR:
			fprintf(
			 stderr,
			 "Unable to run dokan main: mount point error\n" );
			break;

		default:
			fprintf(
			 stderr,
			 "Unable to run dokan main: unknown error: %d\n",
			 result );
			break;
	}
	return( EXIT_SUCCESS );

#else
	fprintf(
	 stderr,
	 "No sub system to mount X File System (XFS) format.\n" );

	return( EXIT_FAILURE );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

on_error:
	if( error != NULL )
	{
		libcnotify_print_error_backtrace(
		 error );
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	if( fsxfsmount_fuse_handle != NULL )
	{
		fuse_destroy(
		 fsxfsmount_fuse_handle );
	}
	fuse_opt_free_args(
	 &fsxfsmount_fuse_arguments );
#endif
	if( fsxfsmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &fsxfsmount_mount_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

