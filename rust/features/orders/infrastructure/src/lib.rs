use orders_application::OrderRepository;
use orders_domain::Order;

#[derive(Default)]
pub struct InMemoryOrderRepository {
    orders: Vec<Order>,
}

impl OrderRepository for InMemoryOrderRepository {
    fn next_id(&self) -> u64 {
        self.orders.len() as u64 + 1
    }

    fn save(&mut self, order: Order) {
        self.orders.push(order);
    }
}
