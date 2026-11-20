#include "thread.h"
#include "cholesky.h"
#include "array_io.h"
#include "matrix.h"

#include <cmath>
#include <cstdio>
#include <ctime>
#include <sched.h>

double
get_time ()
{
  timespec time;
  clock_gettime (CLOCK_MONOTONIC, &time);
  return time.tv_sec + time.tv_nsec * 1e-9;
}

void
thread_init_cpu (thread_data *args, const size_t c, const size_t i)
{
  const size_t p = args->p;
  const size_t e = p > c ? p - c : 0;
  args->q = i;

  if (p <= 2 * c)
    args->cpu = (int)((p <= c) ? i
                       : (i < 2 * e) ? i / 2 + (i % 2) * c : i - e);
  else
    {
      const size_t j = c != 0 ? i % (2 * c) : 0;
      args->cpu = (int)(j / 2 + (j % 2) * c);

      if (c != 0)
        {
          const size_t k = j / 2;
          const size_t rest = p % (2 * c);
          args->q = 2 * (p / (2 * c)) * k
                      + (rest < 2 * k ? rest : 2 * k)
                      + 2 * (i / (2 * c)) + i % 2;
        }
    }
}

comp_status
thread_sync (thread_data *args)
{
  thread_barrier *barrier = args->barrier;
  pthread_mutex_lock (&barrier->mutex);
  const size_t generation = barrier->generation;

  if (args->status != comp_status::SUCCESS
      && barrier->pending == comp_status::SUCCESS)
    barrier->pending = args->status;

  ++barrier->count;
  if (barrier->count == barrier->p)
    {
      barrier->status = barrier->pending;
      barrier->count = 0;
      ++barrier->generation;
      pthread_cond_broadcast (&barrier->cond);
    }
  else
    {
      while (generation == barrier->generation)
        pthread_cond_wait (&barrier->cond, &barrier->mutex);
    }

  comp_status status = barrier->status;
  pthread_mutex_unlock (&barrier->mutex);
  return status;
}

size_t
thread_owner (const size_t row, const size_t p)
{
  const size_t period = 2 * p;
  const size_t i = row % period;
  return i < p ? i : period - 1 - i;
}

void
thread_rows (const size_t first, const size_t p, const size_t q,
             size_t *row, size_t *step)
{
  const size_t period = 2 * p;
  const size_t offset = first % period;
  const size_t second = period - 1 - q;
  *row = first - offset;

  if (offset <= q)
    {
      *row += q;
      *step = second - q;
    }
  else if (offset <= second)
    {
      *row += second;
      *step = period - second + q;
    }
  else
    {
      *row += period + q;
      *step = second - q;
    }
}

void *
thread_func (void *ptr)
{
  thread_data *args = (thread_data *)ptr;
  thread_barrier *barrier = args->barrier;
  thread_shared *shared = args->shared;

  pthread_mutex_lock (&barrier->mutex);
  while (barrier->start == 0)
    pthread_cond_wait (&barrier->cond, &barrier->mutex);
  int start = barrier->start;
  pthread_mutex_unlock (&barrier->mutex);
  if (start < 0)
    return nullptr;

  cpu_set_t cpu;
  CPU_ZERO (&cpu);
  CPU_SET (args->cpu, &cpu);
  if (pthread_setaffinity_np (pthread_self (), sizeof (cpu), &cpu))
    args->status = comp_status::ERROR_CPU;

  if (args->status == comp_status::SUCCESS)
    {
      const size_t size = args->m * args->m;
      for (size_t i = 0; i < size; ++i)
        {
          args->block[i] = 0;
          args->left[i] = 0;
          args->result[i] = 0;
        }

      init_matrix_thread (args);
    }

  args->status = thread_sync (args);
  if (args->status != comp_status::SUCCESS)
    return nullptr;

  if (args->q == 0)
    {
      if (shared->filename
          && read_or_init_matrix (args->n, args->a, shared->filename, args->s))
        args->status = comp_status::ERROR_INPUT;

      if (args->status == comp_status::SUCCESS)
        {
          init_vec_b (args->n, args->a, args->b);
          fprintf (stdout, "Initial matrix:\n");
          print_matrix (args->n, args->a, shared->r);
          fprintf (stdout, "Vector b:\n");
          print_vector (args->n, args->b, shared->r);
        }
    }

  args->status = thread_sync (args);
  if (args->status != comp_status::SUCCESS)
    return nullptr;

  if (args->q == 0)
    {
      shared->t1 = get_time ();
      double norm = get_matrix_norm (args->n, args->a);
      if (norm <= 0)
        args->status = comp_status::ERROR_SINGULAR;
      else
        shared->norm = std::sqrt (norm);
    }

  args->status = thread_sync (args);
  if (args->status == comp_status::SUCCESS)
    {
      args->norm = shared->norm;
      args->status = cholesky_method (args);
    }

  if (args->q == 0)
    shared->t1 = get_time () - shared->t1;
  if (args->status != comp_status::SUCCESS)
    return nullptr;

  if (args->q == 0)
    for (size_t i = 0; i < args->n; ++i)
      shared->x[i] = args->b[i];
  args->status = thread_sync (args);

  if (shared->filename)
    {
      if (args->q == 0
          && read_or_init_matrix (args->n, args->a, shared->filename, args->s))
        args->status = comp_status::ERROR_INPUT;
    }
  else
    init_matrix_thread (args);

  args->status = thread_sync (args);
  return nullptr;
}
