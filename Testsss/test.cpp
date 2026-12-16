#include "pch.h"
#include "../mp2-lab4-queue/Queue.h"
#include "../mp2-lab4-queue/Task.h"

TEST(Queue, can_create_with_positive_size) {
    ASSERT_NO_THROW(Queue<int> q(5));
}

TEST(Queue, throws_on_negative_size) {
    ASSERT_ANY_THROW(Queue<int> q(-5));
}

TEST(Queue, throws_on_zero_size) {
    ASSERT_ANY_THROW(Queue<int> q(0));
}

TEST(Queue, can_get_size) {
    Queue<int> q(10);
    EXPECT_EQ(0, q.GetSize());
}

TEST(Queue, initially_empty) {
    Queue<int> q(5);
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_FALSE(q.IsFull());
    EXPECT_EQ(0, q.GetSize());
}

TEST(Queue, head_starts_at_zero) {
    Queue<int> q(5);
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_EQ(-1, q.GetTailInd());
}

TEST(Queue, tail_moves_correct_on_push) {
    Queue<int> q(5);
    q.push(10);
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_EQ(0, q.GetTailInd());
    q.push(20);
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_EQ(1, q.GetTailInd());
}

TEST(Queue_Internals, head_moves_correct_on_pop) {
    Queue<int> q(5);
    q.push(10); q.push(20); q.push(30);
    EXPECT_EQ(0, q.GetHeadInd());
    q.pop();
    EXPECT_EQ(1, q.GetHeadInd());
    q.pop();
    EXPECT_EQ(2, q.GetHeadInd());
}

TEST(Queue, head_wraps_to_zero_after_boundary) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    q.pop();
    q.pop();
    q.pop();
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Queue, tail_wraps_to_zero_after_boundary) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    EXPECT_EQ(2, q.GetTailInd());
    q.pop();
    q.push(4);
    EXPECT_EQ(0, q.GetTailInd());
    EXPECT_EQ(4, q.back());
}


TEST(Queue, head_and_tail_point_to_same_element) {
    Queue<int> q(1);
    q.push(42);
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_EQ(0, q.GetTailInd());
    EXPECT_EQ(q.GetHeadInd(), q.GetTailInd());
    EXPECT_EQ(42, q.front());
    EXPECT_EQ(42, q.back());
    EXPECT_EQ(1, q.GetSize());
}

TEST(Queue, pop_makes_queue_empty_and_resets_indices_logical) {
    Queue<int> q(1);
    q.push(99);
    q.pop();
    EXPECT_TRUE(q.IsEmpty());
    EXPECT_EQ(0, q.GetHeadInd());
    EXPECT_EQ(-1, q.GetTailInd());
}

TEST(Queue, cannot_push_when_full) {
    Queue<int> q(1);
    q.push(1);
    ASSERT_ANY_THROW(q.push(2));
}

TEST(Queue, can_push_and_pop) {
    Queue<int> q(5);
    ASSERT_NO_THROW(q.push(10));
    ASSERT_NO_THROW(q.push(20));
    EXPECT_EQ(10, q.front());
    EXPECT_EQ(10, q.pop());
    EXPECT_EQ(20, q.front());
}

TEST(Queue, fifo_order_is_preserved) {
    Queue<int> q(5);
    q.push(1); q.push(2); q.push(3);
    EXPECT_EQ(1, q.pop());
    EXPECT_EQ(2, q.pop());
    EXPECT_EQ(3, q.pop());
}

TEST(Queue, throws_on_pop_empty) {
    Queue<int> q(5);
    ASSERT_ANY_THROW(q.pop());
}

TEST(Queue, throws_on_front_empty) {
    Queue<int> q(5);
    ASSERT_ANY_THROW(q.front());
}

TEST(Queue, throws_on_back_empty) {
    Queue<int> q(5);
    ASSERT_ANY_THROW(q.back());
}

TEST(Queue, throws_on_overflow) {
    Queue<int> q(2);
    q.push(1);
    q.push(2);
    ASSERT_ANY_THROW(q.push(3));
}


TEST(Queue, can_create_copied_queue) {
    Queue<int> q(8);
    q.push(10);
    ASSERT_NO_THROW(Queue<int> q1(q));
}

TEST(Queue, copied_queue_is_equal_to_source) {
    Queue<int> q(8);
    q.push(10); q.push(20);
    Queue<int> q1(q);
    EXPECT_EQ(q.front(), q1.front());
    EXPECT_EQ(q.GetSize(), q1.GetSize());
}

TEST(Queue, copied_queue_has_own_memory) {
    Queue<int> q(8);
    q.push(42);
    Queue<int> q1(q);
    q.pop();
    q.push(99);
    EXPECT_EQ(42, q1.front());
    EXPECT_EQ(1, q1.GetSize());
}

TEST(Queue, copy_works_after_wrapping) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    q.pop();
    q.push(4);
    Queue<int> q1(q);
    EXPECT_EQ(3, q1.GetSize());
    EXPECT_EQ(2, q1.pop());
    EXPECT_EQ(3, q1.pop());
    EXPECT_EQ(4, q1.pop());
}

TEST(Queue, can_assign_queue_to_itself) {
    Queue<int> q(4);
    q.push(5);
    ASSERT_NO_THROW(q = q);
    EXPECT_EQ(5, q.front());
}

TEST(Queue, assign_changes_content) {
    Queue<int> q1(4);
    q1.push(100);
    Queue<int> q2(4);
    q2.push(200);
    q2 = q1;
    EXPECT_EQ(100, q2.front());
    EXPECT_EQ(q1.GetSize(), q2.GetSize());
}

TEST(Queue, assign_works_after_wrapping) {
    Queue<int> q1(3);
    q1.push(1); q1.push(2); q1.push(3);
    q1.pop(); q1.pop();
    q1.push(4);
    Queue<int> q2(5);
    q2 = q1;
    EXPECT_EQ(3, q2.pop());
    EXPECT_EQ(4, q2.pop());
    EXPECT_TRUE(q2.IsEmpty());
}

TEST(Queue, assigned_queue_has_own_memory) {
    Queue<int> q1(8);
    q1.push(42);
    Queue<int> q2(8);
    q2 = q1;
    q1.pop();
    q1.push(99);
    EXPECT_EQ(42, q2.front());
    EXPECT_EQ(1, q2.GetSize());
}


TEST(Queue, circular_buffer_wrap_around) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    EXPECT_EQ(1, q.pop());
    EXPECT_EQ(2, q.pop());
    ASSERT_NO_THROW(q.push(4));
    EXPECT_EQ(3, q.front());
    EXPECT_EQ(4, q.back());
    EXPECT_EQ(3, q.pop());
    EXPECT_EQ(4, q.pop());
}

TEST(Queue, multiple_wrap_arounds_work_correctly) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    EXPECT_EQ(1, q.pop()); EXPECT_EQ(2, q.pop()); EXPECT_EQ(3, q.pop());
    q.push(4); q.push(5); q.push(6);
    EXPECT_EQ(4, q.pop()); EXPECT_EQ(5, q.pop()); EXPECT_EQ(6, q.pop());
    q.push(7); q.push(8);
    EXPECT_EQ(7, q.pop()); EXPECT_EQ(8, q.pop());
    EXPECT_TRUE(q.IsEmpty());
}


TEST(Queue, rotate_moves_front_to_back) {
    Queue<int> q(5);
    q.push(1); q.push(2); q.push(3);
    q.rotate();
    EXPECT_EQ(2, q.pop());
    EXPECT_EQ(3, q.pop());
    EXPECT_EQ(1, q.pop());
}

TEST(Queue, rotate_preserves_size_and_elements) {
    Queue<int> q(5);
    q.push(10); q.push(20);
    int sizeBefore = q.GetSize();
    q.rotate();
    EXPECT_EQ(sizeBefore, q.GetSize());
    EXPECT_EQ(20, q.front());
    EXPECT_EQ(10, q.back());
}

TEST(Queue, rotate_does_nothing_for_single_element) {
    Queue<int> q(5);
    q.push(42);
    q.rotate();
    EXPECT_EQ(42, q.front());
    EXPECT_EQ(42, q.back());
    EXPECT_EQ(1, q.GetSize());
}

TEST(Queue, rotate_does_nothing_for_empty_queue) {
    Queue<int> q(5);
    ASSERT_NO_THROW(q.rotate());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(Queue, rotate_works_after_wrapping) {
    Queue<int> q(4);
    q.push(1); q.push(2); q.push(3); q.push(4);
    q.pop(); q.pop();
    q.rotate();
    EXPECT_EQ(4, q.pop());
    EXPECT_EQ(3, q.pop());
}

TEST(Queue, rotate_works_with_tasks) {
    Queue<Task> q(5);
    Task t1(1, 5, 2);
    Task t2(2, 3, 1);
    Task t3(3, 7, 4);
    q.push(t1); q.push(t2); q.push(t3);
    q.rotate();
    EXPECT_EQ(2, q.pop().id);
    EXPECT_EQ(3, q.pop().id);
    EXPECT_EQ(1, q.pop().id);
}


TEST(Queue, get_element_at_returns_correct_logical_order) {
    Queue<int> q(5);
    q.push(10); q.push(20); q.push(30);
    EXPECT_EQ(10, q.GetElementAt(0));
    EXPECT_EQ(20, q.GetElementAt(1));
    EXPECT_EQ(30, q.GetElementAt(2));
}

TEST(Queue, get_element_at_works_after_wrapping) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    q.pop();
    q.push(4);
    EXPECT_EQ(2, q.GetElementAt(0));
    EXPECT_EQ(3, q.GetElementAt(1));
    EXPECT_EQ(4, q.GetElementAt(2));
}

TEST(Queue, get_element_at_throws_on_invalid_index) {
    Queue<int> q(5);
    q.push(1); q.push(2);
    ASSERT_ANY_THROW(q.GetElementAt(-1));
    ASSERT_ANY_THROW(q.GetElementAt(100));
}

TEST(Queue, get_element_at_throws_on_size_index) {
    Queue<int> q(5);
    q.push(1); q.push(2);
    ASSERT_ANY_THROW(q.GetElementAt(2));
}

TEST(Queue, get_element_at_works_with_tasks) {
    Queue<Task> q(5);
    Task t1(1, 5, 2);
    Task t2(2, 3, 1);
    Task t3(3, 7, 4);
    q.push(t1); q.push(t2); q.push(t3);
    EXPECT_EQ(1, q.GetElementAt(0).id);
    EXPECT_EQ(2, q.GetElementAt(1).id);
    EXPECT_EQ(3, q.GetElementAt(2).id);
}


TEST(Queue, works_with_char) {
    Queue<char> q(5);
    q.push('a');
    q.push('b');
    q.push('c');
    EXPECT_EQ('a', q.front());
    EXPECT_EQ('c', q.back());
    EXPECT_EQ('a', q.pop());
    EXPECT_EQ('b', q.front());
}

TEST(Queue, works_with_double) {
    Queue<double> q(5);
    q.push(3.14);
    q.push(2.718);
    q.push(-0.5);
    EXPECT_DOUBLE_EQ(3.14, q.front());
    EXPECT_DOUBLE_EQ(-0.5, q.back());
    EXPECT_DOUBLE_EQ(3.14, q.pop());
    EXPECT_DOUBLE_EQ(2.718, q.front());
}

TEST(Queue, can_store_task_structures) {
    Queue<Task> q(5);
    Task t1(1, 5, 2);
    Task t2(2, 3, 1);
    q.push(t1);
    q.push(t2);
    EXPECT_EQ(1, q.front().id);
    EXPECT_EQ(5, q.front().time);
    EXPECT_EQ(2, q.front().needNodes);
}

TEST(Queue, task_fifo_order_preserved) {
    Queue<Task> q(5);
    Task t1(1, 10, 1);
    Task t2(2, 20, 2);
    Task t3(3, 30, 3);
    q.push(t1); q.push(t2); q.push(t3);
    EXPECT_EQ(1, q.pop().id);
    EXPECT_EQ(2, q.pop().id);
    EXPECT_EQ(3, q.pop().id);
}