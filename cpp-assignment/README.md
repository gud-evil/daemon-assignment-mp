# threads project

Simple daemon-client system in C++. Daemon stores positive integers, multiple CLI clients can connect and interact with it.

## What it does
- Daemon runs in background managing a list of numbers
- CLI clients connect via Unix sockets 
- Numbers get stored with timestamps, always kept sorted
- Multiple clients can work at same time

## Building
Just run `make`. Need g++ with C++17.

```bash
make          # builds everything
make clean    # cleans up
make info     #  build information
make help     #  help info
```

## Running

Start daemon first:
```bash
./build/threads-daemon
```

Then connect with CLI (can run multiple):
```bash
./build/threads-cli  
```

CLI has a simple menu - insert numbers, delete them, print all, etc.

## How it works
- Uses `std::map` to store numbers - keeps them sorted automatically
- Unix domain sockets for IPC (faster than TCP for local stuff)
- One thread per client connection
- Single mutex protects the number store - simple but works

## Files
- `src/daemon/` - daemon code, main logic is in number_store.cpp
- `src/cli/` - client code and CLI interface  
- `src/common/` - shared protocol stuff
- `Makefile` - builds everything

## Testing
Start daemon, then run a few CLI instances. Try inserting same numbers from different clients, should reject duplicates. Numbers always come back sorted.

## Notes
- Only positive integers allowed
- Socket path is `/tmp/threads_b_daemon.sock` 
- Graceful shutdown with Ctrl+C
- If daemon crashes, might need to `rm /tmp/threads_b_daemon.sock`

Pretty straightforward implementation focused on correctness over performance.

# Data Structure Notes

## Main Storage: std::map
Used `std::map<int, timestamp>` for the number store. Key reasons:
- Numbers stay sorted automatically (needed for print_all)
- No duplicates (map keys are unique)
- Fast lookups O(log n)
- Can store timestamp with each number

Considered vector but would need to sort every time. Set doesn't let me store timestamps.

## Thread Management
- `vector<thread>` for client threads - grows as needed
- `atomic<bool>` for server running flag - no locks needed for simple state
- Single mutex on the number store - keeps it simple, prevents races

## IPC Choice
Unix sockets instead of pipes or shared memory:
- File permissions for security
- Multiple clients can connect
- Reliable (TCP-like guarantees)
- Standard socket API

## Memory Safety
Using RAII everywhere:
- `unique_ptr` for client objects
- Custom socket wrapper auto-closes
- `lock_guard` auto-unlocks mutex

Could have used raw pointers but too risky with threads.

## Protocol
Enums for command types - compiler catches missing cases in switch statements.
Simple text protocol instead of binary - easier to debug.

## Performance Notes
- Map operations are O(log n) which is fine for this scale
- One thread per client isn't the most efficient but simpler than thread pools
- Coarse-grained locking (one big mutex) - could optimize later if needed

Main goal was correctness over max performance.
