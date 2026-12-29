namespace Shop.Features.Orders.Domain;

public static class OrderExport
{
    public static void Write(Order order) => File.WriteAllText($"{order.Id}.txt", order.ToString());
}
