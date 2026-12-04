// KnobPilot.app launcher (macOS).
//
// macOS privacy permissions (Full Disk Access, Accessibility) are granted per app. Python
// lives deep inside Homebrew's Cellar, which is hard to pick in System Settings, and its path
// changes on every Python upgrade. This tiny app runs the daemon as a child process; children
// inherit the parent's "responsible process", so the permissions granted to KnobPilot.app apply.
//
// Usage (set by `knobpilot install-service`): KnobPilot <python> -m knobpilot run
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;
static pid_t child;

static void forward(int sig)
{
    if (child > 0) kill(child, sig);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <program> [args...]\n", argv[0]);
        return 64;
    }
    signal(SIGTERM, forward);
    signal(SIGINT, forward);
    signal(SIGHUP, forward);
    int err = posix_spawn(&child, argv[1], NULL, NULL, &argv[1], environ);
    if (err) {
        perror("posix_spawn");
        return 70;
    }
    int status = 0;
    while (waitpid(child, &status, 0) < 0) {
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
