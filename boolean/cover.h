/*
 * cover.h
 *
 *  Created on: Sep 15, 2014
 *      Author: nbingham
 */

#pragma once

#include <boolean/cube.h>

#include <vector>
#include <list>
#include <iostream>

using std::vector;
using std::list;
using std::pair;
using std::ostream;
using std::iterator;

namespace boolean
{
struct cover
{
	cover();
	cover(int val);
	cover(int uid, int val);
	cover(cube s);
	cover(std::vector<cube> s);
	~cover();

	vector<cube> cubes;

	int size() const;
	void reserve(int s);
	void push_back(const cube &s);
	void pop_back();
	cube &back();
	void insert(vector<cube>::iterator position, vector<cube>::iterator first, vector<cube>::iterator last);
	void erase(vector<cube>::iterator first, vector<cube>::iterator last);
	void clear();
	vector<cube>::iterator begin();
	vector<cube>::iterator end();

	bool has(int val) const;
	int count(int val) const;

	bool is_subset_of(const cube &s) const;
	bool is_subset_of(const cover &s) const;
	bool is_tautology() const;
	bool is_null() const;
	int area() const;

	vector<int> vars() const;
	void vars(vector<int> *result) const;
	cover refactor(vector<pair<int, int> > uids);
	cover remote(vector<vector<int> > groups);

	cube supercube() const;
	cube subcube() const;

	cover nulled() const;

	cube mask();
	cover mask(int v);
	cover mask(cube m);
	cover flipped_mask(cube m);
	void hide(int uid);
	void hide(vector<int> uids);
	cover without(int uid);
	cover without(vector<int> uids);
	void cofactor(const cube &s2);
	void cofactor(int uid, int val);
	float partition(cover &left, cover &right) const;

	cover &espresso();
	cover &minimize();

	cover &operator=(cover c);
	cover &operator=(cube c);
	cover &operator=(int val);

	cover &operator&=(cover c);
	cover &operator&=(cube c);
	cover &operator&=(int val);

	cover &operator|=(cover c);
	cover &operator|=(cube c);
	cover &operator|=(int val);

	cover &operator^=(cover c);
	cover &operator^=(cube c);
	cover &operator^=(int val);

	cube &at(int i);
	const cube &at(int i) const;
	cube &operator[](int i);
	const cube &operator[](int i) const;

	// Compute a hash of this structure so that it can be used as a key in a
	// hashmap.
	template <typename hasher>
	void hash(hasher &hash) const {
		hash.put(&cubes);
	}

	void apply(const Mapping<int> &m);

	std::string to_string(ucs::ConstNetlist nets=ucs::ConstNetlist()) const;
	std::string to_string_xfactor(ucs::ConstNetlist nets=ucs::ConstNetlist(), int op=1) const;
	std::string to_string_hfactor(ucs::ConstNetlist nets=ucs::ConstNetlist()) const;
	std::string to_action(ucs::ConstNetlist nets=ucs::ConstNetlist()) const;
	std::string to_action_xfactor(ucs::ConstNetlist nets=ucs::ConstNetlist(), int op=1) const;
	std::string to_action_hfactor(ucs::ConstNetlist nets=ucs::ConstNetlist()) const;
	std::string to_debug() const;
};

ostream &operator<<(ostream &os, cover m);

// Logic Minimization
void espresso(cover &F, const cover &D, const cover &R);
pair<int, int> get_cost(cover &F);
void expand(cover &F, const cover &R, const cube &always);
vector<pair<unsigned int, int> > weights(const cover &F);
cube essential(cover &F, const cover &R, int c, const cube &always);
cube feasible(const cover &F, const cover &R, int c, const cube &free);
bool guided(cover &F, int c, const cube &free);
void reduce(cover &F);
void irredundant(cover &F);

bool mergible(const cover &c1, const cover &c2);

cover choice(const cube &s1, const cover &s2);
cover choice(const cover &s1, const cube &s2);
cover choice(const cover &s1, const cover &s2);
cover parallel(const cube &s1, const cover &s2);
cover parallel(const cover &s1, const cube &s2);
cover parallel(const cover &s1, const cover &s2);

cover local_assign(const cover &s1, const cube &s2, bool stable);
cover local_assign(const cube &s1, const cover &s2, bool stable);
cover local_assign(const cover &s1, const cover &s2, bool stable);
cover remote_assign(const cover &s1, const cube &s2, bool stable);
cover remote_assign(const cube &s1, const cover &s2, bool stable);
cover remote_assign(const cover &s1, const cover &s2, bool stable);
int passes_guard(const cube &encoding, const cube &global, const cover &assume, const cover &guard, cube *total = NULL);
bool violates_constraint(const cube &global, const cover &mutex);
vector<int> passes_constraint(const cover &global, const cover &mutex);
bool vacuous_assign(const cube &encoding, const cover &assignment, bool stable);

cover operator~(cover s1);

cover merge_complement_a1(int uid, const cover &s0, const cover &s1, const cover &F);
cover merge_complement_a2(int uid, const cover &s0, const cover &s1, const cover &F);

cover operator&(cover s1, cover s2);
cover operator&(cover s1, cube s2);
cover operator&(cube s1, cover s2);
cover operator&(cover s1, int s2);
cover operator&(int s1, cover s2);

bool are_mutex(const cover &s1, const cube &s2);
bool are_mutex(const cover &s1, const cover &s2);
bool are_mutex(const cover &s1, const cover &s2, const cover &s3);
bool are_mutex(const cover &s1, const cover &s2, const cover &s3, const cover &s4);

cover operator|(cover s1, cover s2);
cover operator|(cover s1, cube s2);
cover operator|(cube s1, cover s2);
cover operator|(cover s1, int s2);
cover operator|(int s1, cover s2);

cover operator^(cover s1, cover s2);
cover operator^(cover s1, cube s2);
cover operator^(cube s1, cover s2);
cover operator^(cover s1, int s2);
cover operator^(int s1, cover s2);

cover cofactor(const cover &s1, const cube &s2);
cover cofactor(const cover &s1, int uid, int val);

cube supercube_of_complement(const cover &s);

bool operator==(const cover &s1, const cover &s2);
bool operator==(const cover &s1, const cube &s2);
bool operator==(const cube &s1, const cover &s2);
bool operator==(cover s1, int s2);
bool operator==(int s1, cover s2);

bool operator!=(const cover &s1, const cover &s2);
bool operator!=(const cover &s1, const cube &s2);
bool operator!=(const cube &s1, const cover &s2);
bool operator!=(cover s1, int s2);
bool operator!=(int s1, cover s2);

cover weaken(cube term, cover exclusion);
cover weakest_guard(cube term, cover exclusion);
cover weakest_guard(cover implicant, cover exclusion);

}

