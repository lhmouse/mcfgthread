/* This file is part of MCF Gthread.
 * Copyright (C) 2022-2026 LH_Mouse. All wrongs reserved.
 *
 * MCF Gthread is free software. Licensing information is included in
 * LICENSE.md as a whole. The GCC Runtime Library Exception applies
 * to this file.  */

#ifndef __MCFGTHREAD_ATOMIC_
#define __MCFGTHREAD_ATOMIC_
#if !defined __MCF_ATOMIC_GENERATOR_STATE_

#include "fwd.h"

/** Define macros to use atomic operations.
 *
 * If the compiler has builtin support, then it should be preferred; otherwise
 * the standard library is used. Microsoft Visual Studio 2022 has experimental
 * support which seems to suffice.  */
#if defined __GNUC__ || defined __clang__
#  define __MCF_ATOMIC(...)             volatile __VA_ARGS__
#  define __MCF_memory_order_rlx        __ATOMIC_RELAXED
#  define __MCF_memory_order_acq        __ATOMIC_ACQUIRE
#  define __MCF_memory_order_rel        __ATOMIC_RELEASE
#  define __MCF_memory_order_arl        __ATOMIC_ACQ_REL
#  define __MCF_memory_order_cst        __ATOMIC_SEQ_CST
#  define __MCF_atomic_load(p,o)              __atomic_load_n(p,o)
#  define __MCF_atomic_store(p,v,o)           __atomic_store_n(p,v,o)
#  define __MCF_atomic_xchg(p,v,o)            __atomic_exchange_n(p,v,o)
#  define __MCF_atomic_cmpxchg(p,c,v,o,f)     __atomic_compare_exchange_n(p,c,v,0,o,f)
#  define __MCF_atomic_cmpxchg_w(p,c,v,o,f)   __atomic_compare_exchange_n(p,c,v,1,o,f)
#  define __MCF_atomic_fetch_add(p,v,o)       __atomic_fetch_add(p,v,o)
#  define __MCF_atomic_fetch_sub(p,v,o)       __atomic_fetch_sub(p,v,o)
#  define __MCF_atomic_fetch_and(p,v,o)       __atomic_fetch_and(p,v,o)
#  define __MCF_atomic_fetch_or(p,v,o)        __atomic_fetch_or(p,v,o)
#  define __MCF_atomic_fetch_xor(p,v,o)       __atomic_fetch_xor(p,v,o)
#  define __MCF_atomic_thread_fence(o)        __atomic_thread_fence(o)
#  define __MCF_atomic_signal_fence(o)        __atomic_signal_fence(o)
#else
#  include __MCF_C_CXX(<stdatomic.h>, <atomic>)
#  define __MCF_ATOMIC(...)            __MCF_C_CXX(_Atomic __VA_ARGS__, ::std::atomic<__VA_ARGS__>)
#  define __MCF_memory_order_rlx       __MCF_CXX(::std::)memory_order_relaxed
#  define __MCF_memory_order_acq       __MCF_CXX(::std::)memory_order_acquire
#  define __MCF_memory_order_rel       __MCF_CXX(::std::)memory_order_release
#  define __MCF_memory_order_arl       __MCF_CXX(::std::)memory_order_acq_rel
#  define __MCF_memory_order_cst       __MCF_CXX(::std::)memory_order_seq_cst
#  define __MCF_atomic_load(p,o)              atomic_load_explicit(p,o)
#  define __MCF_atomic_store(p,v,o)           atomic_store_explicit(p,v,o)
#  define __MCF_atomic_xchg(p,v,o)            atomic_exchange_explicit(p,v,o)
#  define __MCF_atomic_cmpxchg(p,c,v,o,f)     atomic_compare_exchange_strong_explicit(p,c,v,o,f)
#  define __MCF_atomic_cmpxchg_w(p,c,v,o,f)   atomic_compare_exchange_weak_explicit(p,c,v,o,f)
#  define __MCF_atomic_fetch_add(p,v,o)       atomic_fetch_add_explicit(p,v,o)
#  define __MCF_atomic_fetch_sub(p,v,o)       atomic_fetch_sub_explicit(p,v,o)
#  define __MCF_atomic_fetch_and(p,v,o)       atomic_fetch_and_explicit(p,v,o)
#  define __MCF_atomic_fetch_or(p,v,o)        atomic_fetch_or_explicit(p,v,o)
#  define __MCF_atomic_fetch_xor(p,v,o)       atomic_fetch_xor_explicit(p,v,o)
#  define __MCF_atomic_thread_fence(o)        atomic_thread_fence(o)
#  define __MCF_atomic_signal_fence(o)        atomic_signal_fence(o)
#endif

__MCF_CXX(extern "C" {)
#ifndef __MCF_ATOMIC_IMPORT
#  define __MCF_ATOMIC_IMPORT
#  define __MCF_ATOMIC_INLINE  __MCF_ALWAYS_INLINE
#endif

/* This should be a fixed-width unsigned integer type that is immune to evil
 * integer promotion which might confuse the optimizer.  */
#ifdef __BITINT_MAXWIDTH__
#  define __MCF_ATOMIC_UBITINT(n)   unsigned _BitInt(n)
#else
#  define __MCF_ATOMIC_UBITINT(n)   uint##n##_t
#endif

#pragma push_macro("WIDTH")
#pragma push_macro("INTEGER")
#pragma push_macro("UINTEGER")
#pragma push_macro("UBITINT")
#pragma push_macro("ORDER")
#pragma push_macro("ORDER_A")
#pragma push_macro("ORDER_R")
#pragma push_macro("E_ATOMICIFY")
#pragma push_macro("E_ORDER")
#pragma push_macro("E_ORDER_A")
#pragma push_macro("E_ORDER_R")

#undef WIDTH
#undef INTEGER
#undef UINTEGER
#undef UBITINT
#undef ORDER
#undef ORDER_A
#undef ORDER_R
#undef E_ATOMICIFY
#undef E_ORDER
#undef E_ORDER_A
#undef E_ORDER_R

#define __MCF_ATOMIC_GENERATOR_STATE_   10001
#undef __MCFGTHREAD_ATOMIC_
#include __FILE__
#undef __MCF_ATOMIC_GENERATOR_STATE_

#define __MCF_ATOMIC_GENERATOR_STATE_   65535
#undef __MCFGTHREAD_ATOMIC_
#include __FILE__
#undef __MCF_ATOMIC_GENERATOR_STATE_

#elif __MCF_ATOMIC_GENERATOR_STATE_ == 10001

#  define ORDER   _rlx
#  define ORDER_A  _rlx
#  define ORDER_R  _rlx
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   10002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef ORDER
#  undef ORDER_A
#  undef ORDER_R

#  define ORDER   _acq
#  define ORDER_A  _acq
#  define ORDER_R  _rlx
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   10002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef ORDER
#  undef ORDER_A
#  undef ORDER_R

#  define ORDER   _rel
#  define ORDER_A  _rlx
#  define ORDER_R  _rel
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   10002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef ORDER
#  undef ORDER_A
#  undef ORDER_R

#  define ORDER   _arl
#  define ORDER_A  _acq
#  define ORDER_R  _rel
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   10002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef ORDER
#  undef ORDER_A
#  undef ORDER_R

#  define ORDER   _cst
#  define ORDER_A  _cst
#  define ORDER_R  _cst
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   10002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef ORDER
#  undef ORDER_A
#  undef ORDER_R

#elif __MCF_ATOMIC_GENERATOR_STATE_ == 10002

#  define E_ATOMICIFY(...)  __MCF_CAST_PTR(__MCF_ATOMIC(INTEGER), __VA_ARGS__)
#  define E_ORDER           __MCF_C2(__MCF_memory_order,ORDER)
#  define E_ORDER_A         __MCF_C2(__MCF_memory_order,ORDER_A)
#  define E_ORDER_R         __MCF_C2(__MCF_memory_order,ORDER_R)

#  define WIDTH   b
#  define INTEGER  bool
#  define UINTEGER  bool
#  define UBITINT  bool
#  undef __MCFGTHREAD_ATOMIC_
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   8
#  define INTEGER  int8_t
#  define UINTEGER  uint8_t
#  define UBITINT  __MCF_ATOMIC_UBITINT(8)
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   16
#  define INTEGER  int16_t
#  define UINTEGER  uint16_t
#  define UBITINT  __MCF_ATOMIC_UBITINT(16)
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   32
#  define INTEGER  int32_t
#  define UINTEGER  uint32_t
#  define UBITINT  uint32_t
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   64
#  define INTEGER  int64_t
#  define UINTEGER  uint64_t
#  define UBITINT  uint64_t
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   ptr
#  define INTEGER  intptr_t
#  define UINTEGER  uintptr_t
#  define UBITINT  uintptr_t
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  define WIDTH   z
#  define INTEGER  size_t
#  define UINTEGER  size_t
#  define UBITINT  size_t
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20001
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20002
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__
#  undef WIDTH
#  undef INTEGER
#  undef UINTEGER
#  undef UBITINT

#  undef __MCF_ATOMIC_GENERATOR_STATE_
#  define __MCF_ATOMIC_GENERATOR_STATE_   20003
#  undef __MCFGTHREAD_ATOMIC_
#  include __FILE__

#  undef E_ATOMICIFY
#  undef E_ORDER
#  undef E_ORDER_A
#  undef E_ORDER_R

#elif __MCF_ATOMIC_GENERATOR_STATE_ == 20001

/** Performs an atomic load operation.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @returns the value of the atomic object as an integer.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
INTEGER
__MCF_C3(_MCF_atomic_load_,WIDTH,ORDER)(const volatile void* __mem) __MCF_noexcept
  {
    return __MCF_atomic_load(E_ATOMICIFY(__mem), E_ORDER_A);
  }

/** Performs an atomic load operation.
 *
 * @param `res` shall point to a variable of the specified width, which receives
 *    the value of the atomic object.
 * @param `mem` shall point to an atomic object of the specified width.
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C3(_MCF_atomic_load_p,WIDTH,ORDER)(void* __res, const volatile void* __mem)
      __MCF_noexcept
  {
    INTEGER __rval = __MCF_atomic_load(E_ATOMICIFY(__mem), E_ORDER_A);
    *(INTEGER*) __res = __rval;
  }

/** Performs an atomic store operation.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `val` is the value to store into the atomic object.
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C3(_MCF_atomic_store_,WIDTH,ORDER)(volatile void* __mem, INTEGER __val)
      __MCF_noexcept
  {
    __MCF_atomic_store(E_ATOMICIFY(__mem), __val, E_ORDER_R);
  }

/** Performs an atomic store operation.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `src` shall point to a variable of the specified width, which provides
 *    the value to store into the atomic object.
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C3(_MCF_atomic_store_p,WIDTH,ORDER)(volatile void* __mem, const void* __src)
      __MCF_noexcept
  {
    INTEGER __val = *(const INTEGER*) __src;
    __MCF_atomic_store(E_ATOMICIFY(__mem), __val, E_ORDER_R);
  }

/** Performs an atomic exchange operation.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `val` is the value to store into the atomic object.
 * @returns the previous value of the atomic object as an integer.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
INTEGER
__MCF_C3(_MCF_atomic_xchg_,WIDTH,ORDER)(volatile void* __mem, INTEGER __val)
      __MCF_noexcept
  {
    return __MCF_atomic_xchg(E_ATOMICIFY(__mem), __val, E_ORDER);
  }

/** Performs an atomic exchange operation.
 *
 * @param `res` shall point to a variable of the specified width, which receives
 *    the previous value of the atomic object.
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `src` shall point to a variable of the specified width, which provides
 *    the value to store into the atomic object.
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C3(_MCF_atomic_xchg_p,WIDTH,ORDER)(void* __res, volatile void* __mem,
      const void* __src) __MCF_noexcept
  {
    INTEGER __val = *(const INTEGER*) __src;
    INTEGER __rval = __MCF_atomic_xchg(E_ATOMICIFY(__mem), __val, E_ORDER);
    *(INTEGER*) __res = __rval;
  }

/** Performs an atomic compare-and-exchange operation.
 *
 * If the value of `*mem` compares equal to `*cmp`, then `val` is stored into
 * `*mem` and the function succeeds; otherwise, the value of `*mem` is loaded
 * into `*cmp` and the function fails. The operation is performed atomically.
 * On some architectures, this function may create a loop to recover from
 * spurious failures.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `cmp` shall point to a variable of the specified width, which provides
 *    the value to compare, and when the function fails, receives the current
 *    value of the atomic object.
 * @param `val` is the value to store into the atomic object upon success.
 * @returns whether the comparison succeeds.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_cmpxchg_,WIDTH,ORDER)(volatile void* __mem,
      INTEGER* __cmp, INTEGER __val) __MCF_noexcept
  {
    return __MCF_atomic_cmpxchg(E_ATOMICIFY(__mem), __cmp, __val, E_ORDER, E_ORDER_A);
  }

/** Performs an atomic compare-and-exchange operation.
 *
 * If the value of `*mem` compares equal to `*cmp`, then `*src` is stored into
 * `*mem` and the function succeeds; otherwise, the value of `*mem` is loaded
 * into `*cmp` and the function fails. The operation is performed atomically.
 * On some architectures, this function may create a loop to recover from
 * spurious failures.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `cmp` shall point to a variable of the specified width, which provides
 *    the value to compare, and when the function fails, receives the current
 *    value of the atomic object.
 * @param `src` shall point to a variable of the specified width, which provides
 *    the value to store into the atomic object.
 * @returns whether the comparison succeeds.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_cmpxchg_p,WIDTH,ORDER)(volatile void* __mem,
      void* __cmp, const void* __src) __MCF_noexcept
  {
    INTEGER __cval = *(const INTEGER*) __cmp;
    INTEGER __val = *(const INTEGER*) __src;
    bool __succ = __MCF_atomic_cmpxchg(E_ATOMICIFY(__mem), &__cval, __val, E_ORDER, E_ORDER_A);
    *(INTEGER*) __cmp = __cval;
    return __succ;
  }

/** Performs a weak atomic compare-and-exchange operation.
 *
 * If the value of `*mem` compares equal to `*cmp`, then `val` is stored into
 * `*mem` and the function succeeds; otherwise, the value of `*mem` is loaded
 * into `*cmp` and the function fails. The operation is performed atomically.
 * On some architectures, this function may fail spuriously.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `cmp` shall point to a variable of the specified width, which provides
 *    the value to compare, and when the function fails, receives the current
 *    value of the atomic object.
 * @param `val` is the value to store into the atomic object upon success.
 * @returns whether the comparison succeeds.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_cmpxchg_weak_,WIDTH,ORDER)(volatile void* __mem,
      INTEGER* __cmp, INTEGER __val) __MCF_noexcept
  {
    return __MCF_atomic_cmpxchg_w(E_ATOMICIFY(__mem), __cmp, __val, E_ORDER, E_ORDER_A);
  }

/** Performs a weak atomic compare-and-exchange operation.
 *
 * If the value of `*mem` compares equal to `*cmp`, then `*src` is stored into
 * `*mem` and the function succeeds; otherwise, the value of `*mem` is loaded
 * into `*cmp` and the function fails. The operation is performed atomically.
 * On some architectures, this function may fail spuriously.
 *
 * @param `mem` shall point to an atomic object of the specified width.
 * @param `cmp` shall point to a variable of the specified width, which provides
 *    the value to compare, and when the function fails, receives the current
 *    value of the atomic object.
 * @param `src` shall point to a variable of the specified width, which provides
 *    the value to store into the atomic object.
 * @returns whether the comparison succeeds.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_cmpxchg_weak_p,WIDTH,ORDER)(volatile void* __mem,
      void* __cmp, const void* __src) __MCF_noexcept
  {
    INTEGER __cval = *(const INTEGER*) __cmp;
    INTEGER __val = *(const INTEGER*) __src;
    bool __succ = __MCF_atomic_cmpxchg_w(E_ATOMICIFY(__mem), &__cval, __val, E_ORDER, E_ORDER_A);
    *(INTEGER*) __cmp = __cval;
    return __succ;
  }

#elif __MCF_ATOMIC_GENERATOR_STATE_ == 20002

/** Adds `val` to the value of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `val` is the value to add to the atomic integer.
 * @returns the previous value of the atomic integer.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
INTEGER
__MCF_C3(_MCF_atomic_xadd_,WIDTH,ORDER)(volatile void* __mem, INTEGER __val)
      __MCF_noexcept
  {
    return __MCF_atomic_fetch_add(E_ATOMICIFY(__mem), __val, E_ORDER);
  }

/** Subtracts `val` from the value of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `val` is the value to subtract from the atomic integer.
 * @returns the previous value of the atomic integer.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
INTEGER
__MCF_C3(_MCF_atomic_xsub_,WIDTH,ORDER)(volatile void* __mem, INTEGER __val)
      __MCF_noexcept
  {
    return __MCF_atomic_fetch_sub(E_ATOMICIFY(__mem), __val, E_ORDER);
  }

/** Loads a bit of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `index` is the bit index to load. If the index is out of range, the
 *    behavior is undefined.
 * @returns the value of the specified bit.
 * @since 2.6  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_bt_,WIDTH,ORDER)(const volatile void* __mem, size_t __index)
      __MCF_noexcept
  {
    UINTEGER __old;
    __MCF_EX UBITINT __m;
    __MCF_ASSERT(__index < sizeof(UINTEGER) * 8);
    __m = __MCF_EX (UBITINT) ((UBITINT) 1 << __index);
    __old = (UINTEGER) __MCF_atomic_load(E_ATOMICIFY(__mem), E_ORDER_A);
    return (__old & __m) != 0;
  }

/** Sets a bit of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `index` is the bit index to set. If the index is out of range, the
 *    behavior is undefined.
 * @returns the previous value of the specified bit.
 * @since 2.6  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_bts_,WIDTH,ORDER)(volatile void* __mem, size_t __index)
      __MCF_noexcept
  {
    UINTEGER __old;
    __MCF_EX UBITINT __m;
    __MCF_ASSERT(__index < sizeof(UINTEGER) * 8);
    __m = __MCF_EX (UBITINT) ((UBITINT) 1 << __index);
    __old = (UINTEGER) __MCF_atomic_fetch_or(E_ATOMICIFY(__mem), (INTEGER) __m, E_ORDER);
    return (__old & __m) != 0;
  }

/** Resets (clears) a bit of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `index` is the bit index to reset. If the index is out of range, the
 *    behavior is undefined.
 * @returns the previous value of the specified bit.
 * @since 2.6  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_btr_,WIDTH,ORDER)(volatile void* __mem, size_t __index)
      __MCF_noexcept
  {
    UINTEGER __old;
    __MCF_EX UBITINT __m;
    __MCF_ASSERT(__index < sizeof(UINTEGER) * 8);
    __m = __MCF_EX (UBITINT) ((UBITINT) 1 << __index);
    __old = (UINTEGER) __MCF_atomic_fetch_and(E_ATOMICIFY(__mem), (INTEGER) ~__m, E_ORDER);
    return (__old & __m) != 0;
  }

/** Complements (flips) a bit of an atomic integer.
 *
 * @param `mem` shall point to an atomic integer of the specified width.
 * @param `index` is the bit index to complement. If the index is out of range,
 *    the behavior is undefined.
 * @returns the previous value of the specified bit.
 * @since 2.6  */
__MCF_ATOMIC_INLINE
bool
__MCF_C3(_MCF_atomic_btc_,WIDTH,ORDER)(volatile void* __mem, size_t __index)
      __MCF_noexcept
  {
    UINTEGER __old;
    __MCF_EX UBITINT __m;
    __MCF_ASSERT(__index < sizeof(UINTEGER) * 8);
    __m = __MCF_EX (UBITINT) ((UBITINT) 1 << __index);
    __old = (UINTEGER) __MCF_atomic_fetch_xor(E_ATOMICIFY(__mem), (INTEGER) __m, E_ORDER);
    return (__old & __m) != 0;
  }

#elif __MCF_ATOMIC_GENERATOR_STATE_ == 20003

/** Emits hardware memory fence instructions to ensure that the effects of memory
 * operations are visible in the requested memory order.
 *
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C2(_MCF_thread_fence,ORDER)(void) __MCF_noexcept
  {
    __MCF_atomic_thread_fence(E_ORDER);
  }

/** Prevents the compiler from reordering other instructions which would violate
 * the requested memory order, without generating any hardware instructions.
 *
 * @returns nothing.
 * @since 1.0  */
__MCF_ATOMIC_INLINE
void
__MCF_C2(_MCF_signal_fence,ORDER)(void) __MCF_noexcept
  {
    __MCF_atomic_signal_fence(E_ORDER);
  }

#else  /* `__MCF_ATOMIC_GENERATOR_STATE_` final */

#pragma pop_macro("WIDTH")
#pragma pop_macro("INTEGER")
#pragma pop_macro("UINTEGER")
#pragma pop_macro("UBITINT")
#pragma pop_macro("ORDER")
#pragma pop_macro("ORDER_A")
#pragma pop_macro("ORDER_R")
#pragma pop_macro("E_ATOMICIFY")
#pragma pop_macro("E_ORDER")
#pragma pop_macro("E_ORDER_A")
#pragma pop_macro("E_ORDER_R")

__MCF_CXX(})  /* extern "C"  */
#endif  /* `__MCF_ATOMIC_GENERATOR_STATE_` defined  */
#endif  /* __MCFGTHREAD_ATOMIC_  */
