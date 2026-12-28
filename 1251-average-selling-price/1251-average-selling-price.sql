# Write your MySQL query statement below
SELECT p.product_id,
COALESCE(round(sum(p.price * u.units)/sum(u.units),2),0)
 as average_price 
FROM Prices p
LEFT JOIN UnitsSold u
 on p.product_id = u.product_id
and u.purchase_date between p.start_date and p.end_date
GROUP BY product_id;
