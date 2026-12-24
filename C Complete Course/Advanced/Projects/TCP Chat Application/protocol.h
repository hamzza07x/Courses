#ifndef PROTOCOL_H
#define PROTOCOL_H
/* Line-based chat protocol shared by server and client (UTF-8/ASCII text, '\n' terminated lines).
 * Client -> server : first line = nickname (1-16 chars: letters, digits, '_'), then chat lines or commands:
 *                    /who  list users     /quit  leave
 * Server -> client : "* ..."  server notices,  "<nick> text"  chat messages.
 * Limits protect the server: a line longer than MAX_LINE bytes disconnects the client. */
#define MAX_LINE 512
#define MAX_NICK 16
#define MAX_CLIENTS 32
#endif
