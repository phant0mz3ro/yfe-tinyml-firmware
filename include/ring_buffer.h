#pragma once
#include <stddef.h>
#include <stdint.h>
#include "sensor.h"

// Fixed-size circular buffer of samples. Not thread-safe by itself:
// callers guard push() and copy_ordered() with the same critical section.
template <size_t N>
class RingBuffer {
 public:
  void push(const Sample& s) {
    buf_[head_] = s;
    head_ = (head_ + 1) % N;
    if (count_ < N) count_++;
  }

  bool full() const { return count_ == N; }

  // Copy the N most recent samples into `out`, oldest first.
  void copy_ordered(Sample* out) const {
    size_t idx = (head_ + N - count_) % N;
    for (size_t i = 0; i < count_; i++) {
      out[i] = buf_[idx];
      idx = (idx + 1) % N;
    }
  }

 private:
  Sample buf_[N];
  size_t head_  = 0;
  size_t count_ = 0;
};
