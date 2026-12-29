# Write your MySQL query statement below
with My_cte1 AS(
    SELECT
        DATE_FORMAT(trans_date,'%Y-%m') AS month,
        country, 
        sum(amount) AS trans_total_amount,
        count(*) AS trans_count,

        SUM(CASE
            WHEN state ='approved' THEN 1
            ELSE 0
        END) AS approved_count,

        SUM(CASE
            WHEN state = 'approved' THEN amount
            ELSE 0
        END) AS approved_total_amount

    FROM Transactions 
    GROUP BY month, country
)
SELECT * FROM my_cte1;