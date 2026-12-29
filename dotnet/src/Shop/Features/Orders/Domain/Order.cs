namespace Shop.Features.Orders.Domain;

public record OrderLine(string Sku, int Quantity);

public record Order(Guid Id, IReadOnlyList<OrderLine> Lines, decimal Total);
