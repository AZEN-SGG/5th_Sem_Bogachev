#include "prime.h"

#include <ctime>

static bool
is_prime_candidate (ull value)
{
  for (ull d = 5; d <= value / d; d += 6)
    if (value % d == 0 || value % (d + 2) == 0)
      return false;
  return true;
}

static block_data
count_pairs (ull first, ull width, ull limit)
{
  block_data block;
  bool left = is_prime_candidate (first), right = is_prime_candidate (first + 2);

  for (ull i = 0; i < width; ++i, first += 6)
    {
      bool next_left = is_prime_candidate (first + 6);
      if (left && next_left)
        {
          block.sum += first + (first + 6);
          if (++block.count == limit)
            break;
        }

      bool next_right = is_prime_candidate (first + 8);
      if (right && next_right)
        {
          block.sum += (first + 2) + (first + 8);
          if (++block.count == limit)
            break;
        }

      left = next_left;
      right = next_right;
    }
  return block;
}

ull
prime_sum (ull n, unsigned int m, unsigned int p, shared_data *shared)
{
  const ull max_width = 128;
  ull first = 5;

  while (shared->count < n)
    {
      ull remaining = n - shared->count;
      ull width = (remaining - 1) / p + 1;
      if (width > max_width)
        width = max_width;

      ull step = 6 * width;
      shared->blocks[m] = count_pairs (first + m * step, width, remaining);
      pthread_barrier_wait (&shared->barrier);

      if (m == 0)
        for (unsigned int i = 0; i < p && shared->count < n; ++i)
          {
            block_data block = shared->blocks[i];
            ull need = n - shared->count;
            if (block.count > need)
              block = count_pairs (first + i * step, width, need);
            shared->sum += block.sum;
            shared->count += block.count;
          }

      pthread_barrier_wait (&shared->barrier);
      first += p * step;
    }
  return shared->sum;
}

void *
thread_func (void *ptr)
{
  thread_data *args = (thread_data *)ptr;
  shared_data *shared = args->shared;

  pthread_mutex_lock (&shared->start);
  bool ready = shared->ready;
  pthread_mutex_unlock (&shared->start);
  if (!ready)
    return nullptr;

  timespec start, end;
  clock_gettime (CLOCK_THREAD_CPUTIME_ID, &start);
  args->result = prime_sum (args->n, args->m, args->p, shared);
  clock_gettime (CLOCK_THREAD_CPUTIME_ID, &end);
  args->time = (end.tv_sec - start.tv_sec)
               + (end.tv_nsec - start.tv_nsec) * 1e-9;
  return nullptr;
}
