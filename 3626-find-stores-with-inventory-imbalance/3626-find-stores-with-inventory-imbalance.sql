# Write your MySQL query statement below
WITH ranked_products AS (
    SELECT
        store_id,
        product_name,
        quantity,
        price,
        COUNT(*) OVER (PARTITION BY store_id) AS product_count,
        ROW_NUMBER() OVER (PARTITION BY store_id ORDER BY price DESC, inventory_id ASC) AS exp_rank,
        ROW_NUMBER() OVER (PARTITION BY store_id ORDER BY price ASC, inventory_id ASC) AS cheap_rank
    FROM inventory
),
store_extremes AS (
    SELECT
        store_id,
        MAX(CASE WHEN exp_rank = 1 THEN product_name END) AS most_exp_product,
        MAX(CASE WHEN exp_rank = 1 THEN quantity END) AS most_exp_qty,
        MAX(CASE WHEN cheap_rank = 1 THEN product_name END) AS cheapest_product,
        MAX(CASE WHEN cheap_rank = 1 THEN quantity END) AS cheapest_qty
    FROM ranked_products
    WHERE product_count >= 3
    GROUP BY store_id
)
SELECT
    s.store_id,
    s.store_name,
    s.location,
    e.most_exp_product,
    e.cheapest_product,
    ROUND(e.cheapest_qty / e.most_exp_qty, 2) AS imbalance_ratio
FROM store_extremes e
JOIN stores s
    ON e.store_id = s.store_id
WHERE e.most_exp_qty < e.cheapest_qty
ORDER BY
    imbalance_ratio DESC,
    s.store_name ASC;