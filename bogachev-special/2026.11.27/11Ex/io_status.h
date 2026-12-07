#ifndef IO_STATUS_H
#define IO_STATUS_H

enum io_status
{
  SUCCESS = 0,
  ERROR_OPEN = 1,
  ERROR_READ = 2,
  ERROR_ARGS = 3,
  ERROR_MEM = 4,
  ERROR_THREAD = 5
};

#endif
