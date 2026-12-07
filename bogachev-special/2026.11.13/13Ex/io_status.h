#ifndef IO_STATUS_H
#define IO_STATUS_H

typedef enum io_status_
{
  SUCCESS = 0,
  ERROR_OPEN = -1,
  ERROR_READ = -2,
  ERROR_MEM = -4,
  ERROR_THREAD = -5,
  ERROR_ARGS = -6
} io_status;

#endif
