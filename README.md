<div align="center">

# 🍝 Philosophers

*The classic dining philosophers problem — solved with threads and mutexes*

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![42](https://img.shields.io/badge/42-School-000000?style=flat-square)
![Status](https://img.shields.io/badge/Status-Finished-success?style=flat-square)

</div>

---

## 📖 About

Philosophers is a 42 project that tackles the classic **dining philosophers problem** using `threads` and `mutexes`. The real challenge is managing concurrent access to shared resources without causing `deadlocks` or `data races`. Each philosopher must think, eat, and sleep in their own thread while competing for forks with their neighbors — all without starving to death. Proper synchronization is critical, and timing precision determines whether philosophers live or die.

---

## ✨ Features

- Multi-threaded simulation with `pthread`
- `Mutex`-based synchronization for shared resources (forks)
- Deadlock prevention through careful resource ordering
- Precise timing with `usleep()` and `gettimeofday()`
- Real-time status logging (thinking, eating, sleeping, dying)
- Configurable parameters: number of philosophers, time to die/eat/sleep

---

## 🚀 Usage

```bash
git clone https://github.com/YourName/philosophers.git
cd philosophers
make
./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [optional: number_of_times_each_philosopher_must_eat]
```

**Example:**
```bash
./philo 5 800 200 200
# 5 philosophers, 800ms to die, 200ms to eat, 200ms to sleep
```

---

## 🧠 Key Concepts

- **Threading** — `pthread_create()`, `pthread_join()`, `pthread_detach()`
- **Mutexes** — `pthread_mutex_lock()`, `pthread_mutex_unlock()`
- **Race conditions** — protecting shared data from concurrent access
- **Deadlock avoidance** — preventing circular wait conditions
- **Timing precision** — microsecond-level accuracy for survival checks

---
<div align="center">
  <sub>No philosophers were harmed in the making of this project</sub>
</div>
