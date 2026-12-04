(require '[clojure.string :as str])
(require '[clojure.set :as set])

(defn find-common [rucksack]
  (let [mid (/ (count rucksack) 2)
        first-comp (subs rucksack 0 mid)
        second-comp (subs rucksack mid)]
    (first (set/intersection
            (set first-comp)
            (set second-comp)))))

(defn priority [item]
  (let [c (int item)]
    (if (Character/isLowerCase item)
      (- c 96)
      (- c 38))))

(defn solve []
  (let [rucksacks (str/split-lines (slurp "input.txt"))
        common-items (map find-common rucksacks)
        priority (map priority common-items)]
    (reduce + priority)))

(println (solve))

