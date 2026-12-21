# Logic Layout

## Threads
### UI/Main Thread
Main thread, responsible for managing dialog UI, and anything to do with windows
or inputs from the user. If the window is unable to respond, this is the thread
that pauses. Sends its commands to Logic thread.
### Logic Thread
Thread that handles management of audio buffers, playback and event processing.
Owns all internal data partaning to the current state of the backend of the 
application. Receives commands from UI thread and data from IO thread. Sends
commands to IO thread.
### IO Thread
Thread managing file access, drive management and retreiving buffers containing
unprocessed audio data. Handles everything to do with the API for CD drive
drivers. This thread also checks for available drives and reports when a disc is
inserted orejected. If a disc drive or hard drive is causing a hold up, this is
the thread that pauses. Receives commands from Logic thread, sends data to logic
thread.

## Thread communication
Each thread will have its own Queue for commands received from other threads. The
functions to add a command to a thread's queue will have a locking mechanism to
be thread-safe and have other threads wait while a command is being added. When
threads are ready to execute a command, they pop the oldest command in the queue
and process it. A command is a structure containing a command-type-id along with
data that varies depending on the command-type-id.

This method ensures no inputs from the user dropped and no data is forgotten
about. Lag/situations may cause threads to have their queue pile up, but once
they get to run again they can empty their queue.

A check for queue size would have to be implemented, along with a decision on
what to do with the IO thread if this happens. Additionally, once the queue is
empty, the thread will use a SRW lock with a condition variable that wakes the
thread up once back to being non-empty.

## Audio buffer management
The Logic thread, responsible for audio playback, will contain a buffer
for the currently playing audio along with a good chunk of the audio to come, as
a precaution against small delays from the IO thread.

The IO thread will receive commands from the logic thread, and when that happens
request from the CD drive the next chunks of audio data. That data will be passed
into the section of the buffer provided by a pointer sent by the logic thread.

Additionaly, to provide gapless playback, the IO thread will need to have a
command type that tells it to load the next track. I don't know if accessing the
next track on a CD has long file access times like a hard drive, or if that's
only a thing on an MP3 CD. Either way, if such a thing exists, an extra-long
buffer will have to make up for this load.

I don't know how big my buffers will be yet, as i'm unfamilliar with how much
memory my audio PCM samples will take and how much i need time-wise.

## File/Track management
The Logic thread is responsible for knowing all info about individual tracks.
Names, locations on the disc, file paths, etc. It will be its job to give that
information to the IO thread for finding the file/track or the UI thread to
display song info to the user.

One of my planned features is retreiving info from free CD databases online
for metadata, and as such i'll need to create a temporary thread that sends a web
request and gives data back to the logic thread. This temporary thread handle the
request on its own without being held up waiting for a server response (or lack
thereof).

For these CD databases, there exist multiple free options. The user can select
their favorite in their settings, and that one will be queried first. (Default 
favorite will be chosen when coding this in.) If that one gives back no data, we
go down the list until one does give data for the current disc. If none give back
data, insert default data. Whether data is found or not, it is saved by default.
The user can choose in the settings to not save disc metadata, and look it up
every time. The user can also manually re-check the databases to see if they
now have data, and overwrite the data saved previously.

## Custom Metadata/Programs
The user will also be able to make and save their own metadata and programs for
discs that will automatically load when said disc is detected. These files also
double as places that metadata can be saved when found from databases. When
it comes time= to read a disc's table of contents, a CD hash will be calculated
from it to give that CD an ID. This ID is not just used for retreiving info from
online databases, but also for indexing the user's custom metadata and programs
in save files saved in a folder whose location is of the user's choise (same
folder as exe by default).

The folder will have an XML file with the file name matching the disc hash. For
CD-ROMs, the volume serial number is used. These XML files contain two main
sections, one for metadata and the second for a list of saved programs.

If a metadata file is found for the currently loaded CD, it's loaded in and
replaces the need to call up the online databases. In the menu bar, the user can
still manually request that online databases (or a specific one) be queried for
info. The user can also in the settings edit the metadata of the current disc to
add missing info or modify incorrect info.

The disc's file's list of programs is a list of saved programs (track playing
orders) for discs. Entries in this list have a boolean tag marking them to be
automatically loaded or not. The first entry in the list with this flag will have
the program automatically apply once the disc is done loading. If saved programs
are found but none have the automatically apply flag, then the user will be able
either in the menu bar or the program section select from a drop-down list which
program to apply. In the settings, the user can define what loading a program
means exactly, as in does it restart the disc to do the whole program, does it
start the program once the current song is done or does it let the song play but
finds where that song is in the program and starts from there and if the song
isn't in the program... there'll be options.

## Shuffle
https://archive.is/20210712234332/https://www.wired.com/story/requiem-for-the-ipod-shuffle/
Just like Apple did with the iPod in 2005, I want shuffle to not actually be
random. I won't just shuffle the queue/program, i'll build an algorithm that is
random at its core, but also strictly follows a certain set of rules to have the
random play feel "more random" to a human. This includes not having the first song
be first, not having two sequential songs remain sequential and maybe even have a
weights system to favor either the front half or the back half if a string of
tracks from the same half starts appearing. Of course, in the settings I could
have an option to replace this algorithm with true, lame randomness.

## Ripping
When a user will choose to rip the disc, a new dialog window will pop up letting
them select which tracks to rip (all are selected by default). The program will
also check to see if the ffmpeg command is available in the command line, and if
so, options that are normally greyed out will be available, letting the user rip
to FLAC, MP3, AAC, AIFF, ALAC, OGG, WMA... with bitrate selection. The user also
selects the location path of the ripping folder.

[more documentation to come]