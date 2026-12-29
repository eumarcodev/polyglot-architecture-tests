use orders_domain::{Order, OrderLine};
use shared::OrderPlaced;

pub trait OrderRepository {
    fn next_id(&self) -> u64;
    fn save(&mut self, order: Order);
}

pub trait Pricing {
    fn unit_price_cents(&self, sku: &str) -> u64;
}

pub fn place_order(
    orders: &mut impl OrderRepository,
    pricing: &impl Pricing,
    lines: Vec<OrderLine>,
) -> OrderPlaced {
    let id = orders.next_id();
    let total_cents = lines
        .iter()
        .map(|line| pricing.unit_price_cents(&line.sku) * line.quantity)
        .sum();
    orders.save(Order {
        id,
        lines,
        total_cents,
    });
    OrderPlaced {
        order_id: id,
        total_cents,
    }
}
